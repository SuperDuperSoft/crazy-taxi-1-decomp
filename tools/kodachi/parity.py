"""Compile every C unit of the game with a Kodachi checkout and the original SDK, and compare the assembly.

Needs no game files. Run tools/check/fetch.sh first and build the checkout for each release that the units use:
    python3 -I tools/kodachi/parity.py ~/kodachi
Exit code 0 means every listing is equal byte for byte (line endings aside). This checks the compiler only. MATCH still comes from build.sh.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import re
import subprocess
import sys
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[2]
WORK = Path(os.environ.get("SHCWORK", Path.home() / "shcmatch-work"))
DEFAULT = "r03"             # start.sh: SDK_PATH. The releases that units ask for (+r13 ...) are SDK_R<nn>_PATH there.
HYBRID = ("r01", "r03")     # start.sh takes these from hyb/, the rest from sdk/


def windows(path):
    return "Z:" + str(path).replace("/", "\\")


def arguments(game, name, opts):
    """(release, compiler arguments) of one unit, as build.sh passes them."""
    flags, release, extra, folders = "shc_flags.txt", DEFAULT, [], []
    for opt in opts:
        if re.fullmatch(r"\+\w*flags", opt):
            flags = f"shc_flags.{opt[1:-5]}.txt"
        elif re.fullmatch(r"\+r\d\d", opt):
            release = opt[1:]
        elif opt.startswith("+inc="):
            folders.insert(0, opt[5:])
        elif opt[0] not in "+@":
            extra.append(opt)
    folders.append("src")
    for folder in ("src", "modules", "events", "sdk/include", "sdk"):
        if any((game / folder).glob("*.h")) or any((game / folder).glob("*/*")):
            folders.append(folder)
    text = (game / "tools/1-2-baseline" / flags).read_text().split("-include=")[0]
    include = "-include=" + ",".join(folders)
    return release, [f"src/{name}.c", "-code=asm", *text.split(), include, *extra]


def compile_unit(game, args, work, sdk=None, native=None):
    """The listing as bytes, or an error text. SHC reads a dash inside a path as an option, so work has none."""
    here = os.path.relpath(work, game)
    env = {k: v for k, v in os.environ.items() if not k.startswith("SHC_")}
    if native:
        args = [*args, f"-object={here}/u.s"]
        command, env["SHC_TMP"] = [str(native), f"-subcommand={here}/u.sub"], str(work)
    else:
        args = [a.replace("/", "\\") for a in args] + ["-object=" + windows(work / "u.s")]
        env.update(SHC_LIB=windows(sdk.parent), SHC_INC=windows(sdk.parent), SHC_TMP=windows(work))
        command = [str(WORK / "wibo"), str(sdk), "-subcommand=" + windows(work / "u.sub")]
    (work / "u.sub").write_text("\n".join(args) + "\n")
    for _ in range(4):          # wibo hangs now and then when several run at once
        try:
            run = subprocess.run(command, cwd=game, env=env, stdin=subprocess.DEVNULL, capture_output=True, timeout=10)
        except subprocess.TimeoutExpired:
            continue
        if run.returncode or not (work / "u.s").is_file():
            return (run.stdout + run.stderr).decode(errors="replace").strip() or f"exit code {run.returncode}"
        return (work / "u.s").read_bytes().replace(b"\r", b"")
    return "timed out"


def check(game, build, row):
    """None if both compilers agree on a unit, else the reason."""
    name, opts = row[0], row[5:]
    release, args = arguments(game, name, opts)
    folder = WORK / ("hyb" if release in HYBRID else "sdk")
    sdk = next((p for p in folder.glob(f"shc-v5.?{release}/**/*") if p.name.lower() == "shc.exe"), None)
    if not sdk:
        return f"no SDK {release} under {folder}"
    if not (build / release / "shc").is_file():
        return f"no Kodachi {release} in {build}"
    with TemporaryDirectory(dir="/tmp", prefix="parity") as a, TemporaryDirectory(dir="/tmp", prefix="parity") as b:
        original = compile_unit(game, args, Path(a), sdk=sdk)
        native = compile_unit(game, args, Path(b), native=build / release / "shc")
    for who, result in (("SDK", original), ("Kodachi", native)):
        if isinstance(result, str):
            return f"{who} {release}: {result}"
    return None if native == original else f"{release}: the listings differ"


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("kodachi", type=Path)
    parser.add_argument("--jobs", type=int, default=os.cpu_count())
    args = parser.parse_args()
    build = args.kodachi.resolve() / "build"
    failed = 0
    for name in ("ct1",):
        game = ROOT / f"{name}-us"
        listed = subprocess.check_output([sys.executable, "tools/1-2-baseline/units.py", "--units"], cwd=game, text=True)
        rows = [row for row in map(str.split, listed.splitlines()) if "+src" not in row]      # assembly units skip SHC
        with ThreadPoolExecutor(args.jobs) as pool:
            reasons = list(pool.map(lambda row: check(game, build, row), rows))
        bad = [(row[0], why) for row, why in zip(rows, reasons) if why]
        print(f"{name}: {len(rows) - len(bad)} of {len(rows)} C units equal")
        for unit, why in bad:
            print(f"  {unit}: {why}")
        failed += len(bad)
    sys.exit(failed > 0)


if __name__ == "__main__":
    main()
