#!/usr/bin/env python3
"""Split a Dreamcast executable into one Hitachi asmsh source per function. Stdlib only.

    split_asm.py <1ST_READ.BIN> <base hex> <report.txt> <out dir>

<report.txt> is DcReport output ("F <addr> <size> <name>" lines), or a functions.txt, which may also
hold "D <addr> 0 <name>" lines: a data boundary (where a C unit's @data range starts or ends), not
a function. Every entry starts a new file that runs to the next entry, so the files cover the binary exactly; in input order and
linked with ALIGN=2 they rebuild it byte for byte. Each file exports its label (_<name>) so C that
replaces a function can call the others by name.

With a data.tsv in <out dir> (the declared data, see tools/check/declared.py) the files are also cut at the edges of each
declared stretch: its pieces start at _declared_<addr> and their first line says so. Words of a fill:XXXX row come from that rule,
all others from the binary.

The body is emitted as data words: that is what guarantees the byte match on day one. Turning a
file into real instructions (and then C) is the decomp work itself.
Writes <out dir>/asm/*.src, <out dir>/objects.txt (link order) and <out dir>/functions.txt
("F <addr> <size> <name>", the committed function list setup.sh splits from).
"""
import os as _tp_os, sys as _tp_sys  # noqa: E401  every tools folder on the import path (tools/toolpath.py)
_tp_sys.path.insert(0, _tp_os.path.normpath(_tp_os.path.join(_tp_os.path.dirname(_tp_os.path.abspath(__file__)), '..')))
import toolpath  # noqa: E402,F401
import os
import re
import sys


def declared(path):
    """(start, end, fill value or None) of each declared stretch: rows that touch are one, a fill stays on its own"""
    out = []
    for line in open(path).read().splitlines()[1:] if os.path.exists(path) else []:
        a, b, kind = line.split("\t")[:3]
        a, b, fill = int(a, 16), int(b, 16), int(kind[5:], 16) if kind.startswith("fill:") else None
        if out and out[-1][1] == a and fill is None and out[-1][2] is None:
            out[-1] = (out[-1][0], b, None)
        else:
            out.append((a, b, fill))
    return out


def main():
    if len(sys.argv) != 5:
        raise SystemExit(__doc__)
    data = open(sys.argv[1], "rb").read()
    base = int(sys.argv[2], 16)
    end = base + len(data)
    names = {}
    for line in open(sys.argv[3]):
        p = line.split()
        if len(p) >= 4 and p[0] in ("F", "D"):
            a = int(p[1], 16)
            if base <= a < end:
                names[a] = p[3]
    stretches = declared(os.path.join(sys.argv[4], "data.tsv"))
    for a, b, _ in stretches:
        names.setdefault(a, "declared_%08x" % a)
    for _, b, _ in stretches:
        if b < end:
            names.setdefault(b, "after_%08x" % b)
    starts = sorted(set(names) | {base})
    used = set()
    out = os.path.join(sys.argv[4], "asm")
    os.makedirs(out, exist_ok=True)
    order = []
    for i, a in enumerate(starts):
        b = starts[i + 1] if i + 1 < len(starts) else end
        name = re.sub(r"[^A-Za-z0-9_]", "_", names.get(a, "blob_%08x" % a))
        if name in used:
            name = "%s_%08x" % (name, a)
        used.add(name)
        label = "_" + name
        fname = "%08x_%s.src" % (a, name)
        chunk = data[a - base:b - base]
        row = next((r for r in stretches if r[0] <= a < r[1]), None)
        lines = ["; %08x-%08x %s (%d bytes)%s" % (a, b, name, len(chunk), ", declared data" if row else ""),
                 "          .SECTION    P, CODE, ALIGN=2",
                 "          .EXPORT     %s" % label,
                 "%s:" % label]
        if row and row[2] is not None:
            if len(chunk) % 2:
                raise SystemExit("[ERROR] data.tsv: the fill at %08x has an odd edge" % a)
            lines.append("          .DATAB.W    %d,H'%04X" % (len(chunk) // 2, row[2]))
            chunk = b""
        for o in range(0, len(chunk) - 1, 2):
            lines.append("          .DATA.W     H'%04X" % (chunk[o] | chunk[o + 1] << 8))
        if len(chunk) % 2:
            lines.append("          .DATA.B     H'%02X" % chunk[-1])
        lines.append("          .END")
        text = "\n".join(lines) + "\n"
        path = os.path.join(out, fname)
        # written only when it changes: build.sh and movecheck.py assemble a piece whose source is newer than its object, and a rerun
        # after one entry changed in functions.txt rewrote all 5790 Zombie Revenge pieces (every one then counted as changed)
        if not os.path.exists(path) or open(path).read() != text:
            open(path, "w").write(text)
        order.append(fname)
    open(os.path.join(sys.argv[4], "objects.txt"), "w").write("\n".join(order) + "\n")
    if os.path.abspath(sys.argv[3]) != os.path.abspath(os.path.join(sys.argv[4], "functions.txt")):
        with open(os.path.join(sys.argv[4], "functions.txt"), "w") as f:
            for line in open(sys.argv[3]):
                p = line.split()
                if len(p) >= 4 and p[0] in ("F", "D") and base <= int(p[1], 16) < end:
                    f.write("%s %s %s %s\n" % (p[0], p[1], p[2], p[3]))
    print("%d files, %d named, %d bytes" % (len(order), sum(1 for a, n in names.items() if not n.startswith(("FUN_", "data_", "declared_", "after_"))), len(data)))


if __name__ == "__main__":
    main()
