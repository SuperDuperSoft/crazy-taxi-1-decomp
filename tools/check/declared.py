#!/usr/bin/env python3
"""The data that a game's build takes from the player's disc: <game>-us/data.tsv, one declared range per row.

usage: python3 -I tools/check/declared.py [ct1]             compare every row with your 1ST_READ.BIN
       python3 -I tools/check/declared.py [ct1] --write     trace the data again and replace the traced rows

Columns: start, end_exclusive, class, used_by, link, note.
  class    what the range holds, joined by +: strings, addresses, zeros, values. Or fill:XXXX, one 16-bit value over and over.
  used_by  the function that leads to it: its own code loads the address, or the address of a table that points there.
           - when nothing does.
  link     direct, table, both, or - (see used_by).
  note     what the range is, for rows that were read by hand. The tool never replaces such a row.

A unit always wins: where its code or @data covers a declared range, the unit's bytes count and the declaration does not.
So nobody has to edit data.tsv to add a unit. No game bytes in this file: addresses, classes and our own notes only.
"""
import argparse
import bisect
from collections import defaultdict, deque
from pathlib import Path
import re
import struct
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import exact_count
import common

BASE = common.BASE
ROOT = Path(__file__).resolve().parents[2]
COLUMNS = ["start", "end_exclusive", "class", "used_by", "link", "note"]
KINDS = ("strings", "addresses", "zeros", "values")
LEAST = 1024         # a stretch without code must be this long before its rows are traced by the tool
LINKED = 0x0C        # the game is linked at the cached mirror: no pointer in its data uses another one


def parse(text, size):
    """Rows (start, end, class, used_by, link, note), in order and without overlap. Raises ValueError."""
    lines = text.splitlines()
    if not lines or lines[0].split("\t") != COLUMNS:
        raise ValueError("data.tsv: the first line must name the columns")
    out, last = [], BASE
    for n, line in enumerate(lines[1:], 2):
        row = line.split("\t")
        try:
            if len(row) != len(COLUMNS):
                raise ValueError("needs %d columns" % len(COLUMNS))
            start, end, kind, user, link, note = row
            if not all(re.fullmatch("[0-9A-F]{8}", x) for x in (start, end)):
                raise ValueError("bad address")
            start, end = int(start, 16), int(end, 16)
            if not last <= start < end <= BASE + size or (start | end) & 1:
                raise ValueError("overlaps, is out of order, is odd or leaves the image")
            if not re.fullmatch("fill:[0-9A-F]{4}", kind) and (
                    not kind or kind.split("+") != [k for k in KINDS if k in kind.split("+")]):
                raise ValueError("unknown class " + kind)
            if user == "-":
                if link != "-" or not note:
                    raise ValueError("a range that nothing leads to needs a note")
            elif not re.fullmatch("[0-9A-F]{8}", user) or link not in ("direct", "table", "both"):
                raise ValueError("bad used_by or link")
        except ValueError as e:
            raise ValueError("data.tsv line %d: %s" % (n, e)) from None
        out.append((start, end, kind, user, link, note))
        last = end
    return out


def load(folder, size):
    path = Path(folder) / "data.tsv"
    return parse(path.read_text(encoding="utf8"), size) if path.is_file() else []


def minus(spans, taken):
    """The parts of sorted [start, end) spans that the taken spans leave"""
    taken, out = sorted(taken), []
    for s, e in spans:
        for a, b in taken[max(0, bisect.bisect_right(taken, (s, s)) - 1):]:
            if a >= e:
                break
            if b > s:
                if a > s:
                    out.append((s, a))
                s = max(s, b)
        if s < e:
            out.append((s, e))
    return out


def covered(units):
    spans = []
    for a, b in sorted([(s, e) for _, s, e, _ in units if s < e] + [d for *_, d in units if d]):
        if spans and a <= spans[-1][1]:
            spans[-1] = spans[-1][0], max(b, spans[-1][1])
        else:
            spans.append((a, b))
    return spans


def count(rows, units):
    """(bytes of declared data, bytes of declared fill) outside the units"""
    taken = covered(units)
    size = lambda fill: sum(e - s for s, e in minus([r[:2] for r in rows if r[2].startswith("fill:") == fill], taken))
    return size(False), size(True)


def trace(res, units):
    """The data that code leads to, as rows, from classify.analyse(). Two steps: code loads the address of an object, and every
    aligned word of a reached object that is an address in the image reaches another one. An object runs to the next such address."""
    im, flows = res["image"], res["flows"]
    data = [(s, e, cls, kind) for s, e, cls, kind, *_ in res["rows"] if cls in ("data", "strings")]
    texts = {s for s, _, cls, _, conf, *_ in res["rows"] if cls == "strings" and conf == "high"}      # short text inside an object can be chance
    solid = sorted((s, e) for s, e, cls, kind, *_ in res["rows"] if cls in ("code", "pool", "unknown") or kind == "fill")
    solid = covered([("", s, e, None) for s, e in solid + res["matched"]])
    quiet = [(s, e) for s, e in minus([(BASE, im.end)], solid) if e - s >= LEAST]
    tables = sorted((d[0], d[1], s) for _, s, _, d in units if d)

    code, words = {}, defaultdict(list)
    for a in sorted(flows):
        for t in flows[a].addresses:
            code.setdefault(t, a)
    for s, e in quiet:
        for o in range(s + 3 & -4, e - 3, 4):
            v = im.long(o)
            if v >> 24 == LINKED and im.inside(v):
                words[v].append(o)
    marks = sorted(set(code) | set(words))

    spans = []
    for s, e, *_ in data:
        if any(a <= s and e <= b for a, b in quiet):
            if spans and spans[-1][1] == s:
                spans[-1] = spans[-1][0], e
            else:
                spans.append((s, e))
    objects = []
    for s, e in spans:
        cuts = [s] + marks[bisect.bisect_right(marks, s):bisect.bisect_left(marks, e)] + [e]
        if len(cuts) > 2 and cuts[1] - s < 32 and s not in code and s not in words and set(im.data[s - BASE:cuts[1] - BASE]) <= {0, 0xEE}:
            del cuts[1]                          # the filler in front of a file's first object
        objects += zip(cuts, cuts[1:])
    starts = [s for s, _ in objects]

    def find(a):
        i = bisect.bisect_right(starts, a) - 1
        return i if i >= 0 and a < objects[i][1] else None

    found, todo, out = {}, deque(), defaultdict(list)
    for t in sorted(code):
        i = find(t)
        if i is not None and i not in found:
            found[i] = code[t], "direct"
            todo.append(i)
    for t in sorted(words):
        j = find(t)
        if j is None:
            continue
        for o in words[t]:
            i = find(o)
            if i is not None:
                out[i].append(j)
            elif j not in found:                 # a pointer in a unit's own table
                unit = next((u for a, b, u in tables if a <= o < b), None)
                if unit is not None:
                    found[j] = unit, "table"
                    todo.append(j)
    while todo:
        i = todo.popleft()
        for j in out[i]:
            if j not in found:
                found[j] = found[i][0], "table"
                todo.append(j)

    at, rows = [s for s, *_ in data], []
    for i, (s, e) in enumerate(objects):
        if i not in found:
            continue
        kinds = set()
        for a, b, cls, kind in data[bisect.bisect_right(at, s) - 1:bisect.bisect_left(at, e)]:
            if b > s and kind != "small":
                kinds.add("strings" if a in texts else kind if kind in KINDS else "values")
        user, link = found[i]
        if rows and rows[-1][1] == s and rows[-1][3] == user:
            kinds |= rows[-1][2]
            rows[-1] = rows[-1][0], e, kinds, user, link if link == rows[-1][4] else "both"
        else:
            rows.append((s, e, kinds, user, link))
    even = []
    for s, e, kinds, user, link in rows:         # text can end at an odd address: the next row starts there, so move the cut up
        s, e = s + (s & 1), e + (e & 1)
        even.append((s, e, "+".join(k for k in KINDS if k in kinds) or "values", "%08X" % user, link, ""))
    return [r for r in even if r[0] < r[1]]


def epilogue(im, s, e):
    """Address of a function's end in s..e, or None: it takes pr off the stack and returns within a few instructions"""
    half = lambda a: struct.unpack_from("<H", im.data, a - BASE)[0]
    words = [half(a) for a in range(s + 1 & -2, e - 1, 2)]
    return next((s + 2 * i for i, w in enumerate(words) if w == 0x4F26 and 0x000B in words[i + 1:i + 8]), None)


def verify(rows, units, res):
    """What is wrong with the declared rows, as text. res: classify.analyse()"""
    im, bad, taken = res["image"], [], covered(units)
    traced = [r[:2] for r in trace(res, units)]
    traced = covered([("", s, e, None) for s, e in traced])
    solid = [(s, e, cls) for s, e, cls, kind, conf, *_ in res["rows"] if cls in ("code", "pool", "unknown")]
    for start, end, kind, user, _, note in rows:
        for s, e in minus([(start, end)], taken):
            where = "%08X-%08X" % (s, e)
            hit = next((x for x in solid if x[0] < e and s < x[1]), None)
            if hit:
                bad.append("%s: %08X reads as %s" % (where, hit[0], hit[2]))
            if kind.startswith("fill:"):
                if im.data[s - BASE:e - BASE] != struct.pack("<H", int(kind[5:], 16)) * ((e - s) // 2):
                    bad.append(where + ": is not that fill")
                continue
            if epilogue(im, s, e):
                bad.append("%s: a function seems to end at %08X" % (where, epilogue(im, s, e)))
            if not note:
                rest = minus([(s, e)], traced)
                if rest:
                    bad.append("%s: no code leads to %08X-%08X" % (where, *rest[0]))
    return bad


def merge(traced, hand):
    """Traced rows, cut where a row that a person wrote (note filled in) already says what the range is"""
    out = list(hand)
    for s, e, *rest in traced:
        out += [(a, b, *rest) for a, b in minus([(s, e)], sorted(h[:2] for h in hand))]
    return sorted(out)


def text(rows):
    return "\n".join(["\t".join(COLUMNS)] + ["%08X\t%08X\t%s\t%s\t%s\t%s" % r for r in rows]) + "\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("game", nargs="?", default="ct1", choices=("ct1",))
    parser.add_argument("--write", action="store_true", help="trace again and replace the rows without a note")
    args = parser.parse_args()
    import classify
    folder, size = ROOT / (args.game + "-us"), common.SIZES[args.game]
    image = (folder / "1ST_READ.BIN").read_bytes()
    if len(image) != size:
        parser.error("%s/1ST_READ.BIN is not the US file" % folder)
    rows, units = load(folder, size), exact_count.units(str(folder))
    res = classify.analyse(image, classify.functions(folder), units, rows)
    if args.write:
        rows = merge(trace(res, units), [r for r in rows if r[5]])
        common.save(folder / "data.tsv", text(rows).encode())
        parse(text(rows), size)
    bad = verify(rows, units, res)
    print("\n".join(bad))
    left = [(s, e) for s, e, cls, *_ in res["rows"] if cls in ("data", "strings")]
    left = minus(covered([("", s, e, None) for s, e in left]), [r[:2] for r in rows])
    data, fill = count(rows, units)
    print("%s: %d rows, %s bytes of data and %s of fill declared, %s bytes of data not declared" % (
        args.game, len(rows), format(data, ","), format(fill, ","), format(sum(e - s for s, e in left), ",")))
    for s, e in left:
        print("  not declared: %08X-%08X" % (s, e))
    sys.exit(bool(bad))


if __name__ == "__main__":
    main()
