"""Assembly in the build, split by what its own file says about its origin: shown, or not shown yet.

usage: python3 -I tools/check/asmshare.py [--list]     (repo root, no disc needed)

A `.src` file counts with its whole range. A C file with inline assembly counts with its whole range too, unless most of it is C: then
its `ASM:` line says which parts are assembly, and only files that leave the origin open are counted here. Such a line may end in
`Open: NAME BYTES, NAME BYTES.`: then the file's other functions are C or shown, and only these bytes count.
The README counts assembly of unshown origin as open. See docs/assembly-origin.md.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
UNIT = re.compile(r"@unit ([0-9A-F]{8})-([0-9A-F]{8})")
OPEN = re.compile(r"not proven|no source is known for this one|nl_set_cull_range is inline assembly, copied")


PART = re.compile(r"Open: ((?:\w+ \d+(?:, )?)+)\.")


def files(game, root=ROOT):
    """(path, bytes, origin shown) of each assembly unit."""
    for path in sorted((root / f"{game}-us/src").rglob("*")):
        if path.suffix not in (".c", ".src"):
            continue
        text = path.read_text(encoding="latin1")
        unit = UNIT.search(text.split("\n", 1)[0])
        if not unit:
            continue
        note = re.sub(r"[\s;]+", " ", text[:3000]) if "ASM:" in text[:3000] else ""
        if path.suffix == ".c" and not OPEN.search(note) and "own_asm" not in path.parts:
            continue
        part = PART.search(note)
        size = sum(int(n) for n in re.findall(r" (\d+)", part[1])) if part else int(unit[2], 16) - int(unit[1], 16)
        yield path.relative_to(root).as_posix(), size, not OPEN.search(note)


def main():
    for game in ("ct1",):
        rows = list(files(game))
        for shown, label in ((True, "origin shown"), (False, "origin not shown yet")):
            part = [r for r in rows if r[2] == shown]
            print(f"{game} assembly, {label}: {sum(r[1] for r in part):,} bytes in {len(part)} files")
            if "--list" in sys.argv and not shown:
                print("".join(f"  {n:5} {path}\n" for path, n, _ in part), end="")


if __name__ == "__main__":
    main()
