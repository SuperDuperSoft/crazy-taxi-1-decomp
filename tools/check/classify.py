#!/usr/bin/env python3
"""Sort the bytes that no unit covers into code, literal pools, data, strings, padding and unknown.

usage: python3 -I tools/check/classify.py [--write]     (repo root, 1ST_READ.BIN in ct1-us/)

Reads the images and changes nothing in them. Output holds addresses, sizes, counts and reasons, never game bytes.
It needs no build. The rows cover every byte that no unit covers. See docs/classification.md.

How a byte gets its class, strongest evidence first:
  code      control flow reaches it from a trusted entry: a matched unit, a catalogued function that decodes cleanly, or the
            address where the file starts. A new entry needs a direct call (high), an address in a pool or table (medium), or
            only a typical first instruction between known code (low), and its whole flow must decode.
  pool      such code loads it (mov.w/mov.l @(disp,pc), mova), or it is a switch table that such code reads.
  padding   a short nop, EEEE or zero filler up to an alignment boundary, or a long run of one nonzero 16-bit value.
  strings   NUL-terminated text (ASCII or Shift-JIS).
  data      what is left when it does not look like code. high: code loads the object's address and the byte is within 4 KB of
            it. medium: farther, or only another data word points at the object. low: nothing points at it.
  unknown   what is left and still reads as instructions: from enough of its addresses, control flow decodes cleanly to a
            return. The run prints how often that test misses matched code and how often it fires on matched @data tables.
"""
import argparse
import bisect
from collections import Counter, defaultdict
import math
from pathlib import Path
import struct
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import exact_count
import declared
import common

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "ct1-us" / "tools"))
from shdis import decode  # noqa: E402

BASE = 0x0C010000
NEAR = 4096
WINDOW = 128         # halfwords in one look at whether bytes read as code
STEPS = 8            # instructions that a flow needs to count in that look
MISS = 0.01          # share of matched code windows that the look may miss
CLASSES = ("code", "pool", "strings", "data", "padding", "unknown")
PUSH = {0x4F22} | {0x2F06 | r << 4 for r in range(8, 15)} | {0xFF0B | r << 4 for r in range(12, 16)}


class Image:
    def __init__(self, data):
        self.data, self.end = data, BASE + len(data)

    def half(self, a):
        return struct.unpack_from("<H", self.data, a - BASE)[0]

    def long(self, a):
        return struct.unpack_from("<I", self.data, a - BASE)[0]

    def inside(self, a, n=1):
        return BASE <= a and a + n <= self.end

    def fold(self, v):
        """v as an address in the image (cached and uncached mirrors), or None"""
        if v >> 24 not in (0x0C, 0x8C, 0xAC):
            return None
        a = v & 0x1FFFFFFF
        return a if self.inside(a) else None


class Flow:
    """Everything control flow reaches from one entry."""
    def __init__(self, image, entry, stops=()):
        self.entry = entry
        self.ops, self.pools, self.calls, self.addresses = set(), {}, {}, {}
        self.bad = self.returns = self.open_switch = False
        self.why = ""
        self.stops = stops
        self.walk(image)

    def fail(self, why):
        if not self.bad:
            self.bad, self.why = True, why

    def pool(self, a, n):
        self.pools[a] = max(n, self.pools.get(a, 0))

    def walk(self, im):
        todo, walked = [(self.entry, {}, None)], set()      # a branch may land on a delay slot, so slots are not walked yet
        while todo:
            pc, regs, mova = todo.pop()
            regs = dict(regs)
            while True:
                if not im.inside(pc, 2) or pc & 1:
                    self.fail("leaves the image")
                    break
                if pc in walked:
                    break
                walked.add(pc)
                if pc in self.stops and pc != self.entry:
                    self.calls.setdefault(pc, pc)         # runs or branches into the next function
                    self.returns = True
                    break
                w = im.half(pc)
                text, at, size, target = decode(w, pc)
                op = text.split()[0]
                if op in (".word", "sleep", "ldtlb") or op == "trapa":
                    self.fail("%s at %08X" % ("no instruction" if op == ".word" else op, pc))
                    break
                self.ops.add(pc)
                delay = op in ("bra", "bsr", "bt/s", "bf/s", "jsr", "jmp", "rts", "rte", "braf", "bsrf")
                if delay:
                    if not im.inside(pc + 2, 2):
                        self.fail("leaves the image")
                        break
                    slot = decode(im.half(pc + 2), pc + 2)
                    sop = slot[0].split()[0]
                    if sop == ".word" or slot[1] is not None or slot[3] is not None or sop in (
                            "jsr", "jmp", "rts", "rte", "braf", "bsrf", "mova", "trapa"):
                        self.fail("bad delay slot at %08X" % (pc + 2))
                        break
                    self.ops.add(pc + 2)
                n = w >> 8 & 15
                if at is not None:
                    if not im.inside(at, size):
                        self.fail("loads outside the image at %08X" % pc)
                        break
                    self.pool(at, size)
                    regs.pop(n, None)
                    if size == 4:
                        v = im.fold(im.long(at))
                        if v is not None:
                            regs[n] = v
                            self.addresses.setdefault(v, pc)
                elif op == "mova":
                    if not im.inside(target, 4):
                        self.fail("mova outside the image")
                        break
                    mova = pc, target
                    self.pool(target, 4)
                    regs.pop(0, None)
                elif op in ("jsr", "jmp") and n in regs:
                    v = regs[n]
                    self.calls.setdefault(v, pc)
                elif w & 0xF00F == 0x6003:                # mov rm,rn
                    m = w >> 4 & 15
                    if m in regs:
                        regs[n] = regs[m]
                    else:
                        regs.pop(n, None)
                elif w >> 12 in (5, 6, 7, 0xE) or w >> 12 == 0 and w & 15 in (2, 9, 10, 12, 13, 14) or w >> 12 in (3, 4):
                    regs.pop(n, None)
                elif w >> 12 in (2, 8, 0xC):
                    regs.pop(0, None)
                    if w >> 12 == 2 and w & 15 > 7:
                        regs.pop(n, None)
                if op in ("jsr", "bsr", "bsrf"):
                    for r in range(8):
                        regs.pop(r, None)
                if op == "bsr":
                    if not im.inside(target, 2):
                        self.fail("calls outside the image at %08X" % pc)
                        break
                    self.calls.setdefault(target, pc)
                elif op in ("bt", "bf", "bt/s", "bf/s", "bra"):
                    if not im.inside(target, 2):
                        self.fail("branches outside the image at %08X" % pc)
                        break
                    todo.append((target, regs, mova))
                elif op == "braf":
                    self.switch(im, pc, mova, todo)
                elif op == "jmp" and n not in regs:
                    self.jump_table(im, pc, mova, todo)
                if op in ("rts", "rte", "jmp", "braf"):
                    self.returns = True
                if op in ("rts", "rte", "jmp", "braf", "bra"):
                    break
                pc += 4 if delay else 2

    def switch(self, im, pc, mova, todo):
        """A table of 16-bit distances (from the braf + 4) that ends where the first case behind it begins"""
        if mova is None or not 0 < pc - mova[0] <= 14 or not any(
                im.half(p) & 0xF00F == 0x000D for p in range(mova[0] + 2, pc, 2)):
            self.open_switch = True
            return
        t, cases = mova[1], []
        while im.inside(t, 2) and t < min([c for c in cases if c > mova[1]] + [im.end]):
            c = pc + 4 + struct.unpack("<h", struct.pack("<H", im.half(t)))[0]
            if c & 1 or abs(c - pc) > 0x4000 or not im.inside(c, 2) or t in self.ops or mova[1] <= c <= t:
                break
            cases.append(c)
            self.pool(t, 2)
            t += 2
        self.open_switch |= not cases
        todo += [(c, {}, None) for c in cases]

    def jump_table(self, im, pc, mova, todo):
        if mova is None or not 0 < pc - mova[0] <= 14:
            return
        t = mova[1]
        while im.inside(t, 4) and t not in self.ops:
            c = im.fold(im.long(t))
            if c is None or c & 1 or abs(c - pc) > 0x4000:
                break
            self.pool(t, 4)
            todo.append((c, {}, None))
            t += 4

    def clean(self):
        words = {p + k for p, n in self.pools.items() for k in range(0, n, 2)}
        return not self.bad and self.returns and not words & self.ops


def starts_like_code(im, a):
    if im.half(a) in PUSH or im.half(a) >> 8 == 0x7F and im.half(a) & 0x80:
        return True
    # leaf after the previous function's end
    if a - 4 < BASE:
        return False
    w = im.half(a - 4)
    return w == 0x000B or w & 0xF0FF in (0x402B, 0x0023) or w >> 12 == 0xA


class Looks:
    """From how many of a window's addresses does control flow decode cleanly to a return? Code: nearly all. Data: nearly none."""
    def __init__(self, im, stops):
        self.im, self.stops, self.seen, self.limit = im, stops, {}, 0.0

    def reads(self, a):
        if a not in self.seen:
            f = Flow(self.im, a, self.stops) if self.im.half(a) else None
            self.seen[a] = f is not None and len(f.ops) >= STEPS and f.clean()
        return self.seen[a]

    def score(self, a, stop):
        words = range(a, min(a + WINDOW * 2, stop) - 1, 2)
        return sum(map(self.reads, words)) / max(1, len(words))

    def calibrate(self, code, data):
        """Set the limit that misses MISS of matched code. (code windows, data windows, share of data windows over the limit)"""
        def sample(spans, every):
            at = [(a, e) for s, e in spans for a in range(s, e - WINDOW * 2 + 1, WINDOW * 2)]
            return sorted(self.score(a, e) for a, e in at[::every])
        good, bad = sample(code, 8), sample(data, 1)
        self.limit = max(good[int(len(good) * MISS)], 2 / WINDOW) if good else 0.5
        return len(good), len(bad), sum(x >= self.limit for x in bad)


def text_end(data, i, stop):
    """end of a NUL-terminated string at i (after its NUL), or None"""
    j = data.find(b"\0", i, stop)
    if j - i < 4:
        return None
    raw = data[i:j]
    if any(c < 32 and c not in (9, 10, 13, 27) or c == 127 for c in raw):
        return None
    try:
        text = raw.decode("ascii")
    except UnicodeDecodeError:
        try:
            text = raw.decode("cp932")
        except UnicodeDecodeError:
            return None
        # float and texture bytes decode by chance: want ordinary Japanese text, not half-width kana or rare signs
        if sum("\u3000" <= c <= "\u9fff" or "\uff01" <= c <= "\uff5e" or c.isascii() for c in text) < 0.95 * len(text) or len(raw) < 6:
            return None
    letters = sum(c.isalnum() or c == " " for c in text)
    return j + 1 if letters >= 0.6 * len(text) or "%" in text and len(text) >= 4 and letters else None


def kind_of(im, s, e):
    words = [im.long(a) for a in range(s + 3 & -4, e - 3, 4)]
    if not any(im.data[s - BASE:e - BASE]):
        return "zeros"
    if len(words) < 2:
        return "small"
    live = [w for w in words if w]
    if sum(w >> 24 in (0x0C, 0x8C, 0xAC) for w in live) >= 0.5 * len(live):
        return "addresses"
    def real(w):
        x = w >> 23 & 0xFF
        return 0x67 <= x <= 0x96
    if sum(map(real, live)) >= 0.8 * len(live):
        return "floats"
    return "numbers"


def runs(flags, start, step=1):
    """[start, end) stretches of true flags"""
    out, at = [], None
    for i, f in enumerate(flags):
        if f and at is None:
            at = i
        elif not f and at is not None:
            out.append((start + at * step, start + i * step))
            at = None
    if at is not None:
        out.append((start + at * step, start + len(flags) * step))
    return out


def functions(folder):
    """Rows (start, size, name) of a game's functions.txt"""
    with open(Path(folder) / "functions.txt") as f:
        return [(int(r[1], 16), int(r[2]), r[3]) for r in map(str.split, f) if r and r[0] == "F"]


def analyse(data, functions, units, declarations=()):
    """data: the image; functions: functions(); units: exact_count.units(); declarations: declared.load(). A shape alone
    does not make code there, nor an address where the row has a note (read by hand). A call still does, so a wrong row shows."""
    im = Image(data)
    size = len(data)
    covered = bytearray(size)
    matched, tables = [], [d for *_, d in units if d]
    for _, s, e, d in units:
        for x in [(s, e)] + ([d] if d else []):
            covered[x[0] - BASE:x[1] - BASE] = b"\1" * (x[1] - x[0])
        if s < e:
            matched.append((s, e))
    listed = {a: (n, name) for a, n, name in functions}
    starts = sorted(listed)

    # 1. trusted code
    flows, rejected = {}, []
    grade, why = {}, {}
    for a in starts:
        f = Flow(im, a, listed)
        if covered[a - BASE] or not f.bad:           # may loop for ever, or copy itself
            flows[a], grade[a], why[a] = f, "high", "catalogued"
        else:
            rejected.append((a, listed[a][0], listed[a][1], f.why))
    ops, pool = {}, {}

    def absorb(f):
        for x in f.ops:
            ops.setdefault(x, f.entry)
        for p, n in f.pools.items():
            for k in range(n):
                pool.setdefault(p + k, f.entry)

    for f in flows.values():
        absorb(f)

    def attempt(a, g, reason, entry_shape):
        if a & 1 or not im.inside(a, 2) or a in flows or a in ops or a in pool or covered[a - BASE]:
            return False
        if entry_shape and not starts_like_code(im, a):
            return False
        if g != "high" and any(r[0] <= a < r[1] and (g == "low" or r[5]) for r in declarations):
            return False
        f = Flow(im, a, flows)
        if not f.clean() or any(x in pool for x in f.ops) or any(p + k in ops for p, n in f.pools.items() for k in range(n)):
            return False
        flows[a], grade[a], why[a] = f, g, reason
        absorb(f)
        return True

    def grow(seen=set()):
        done = set()
        while True:
            todo = [a for a in flows if a not in done]
            if not todo:
                return
            for a in todo:
                done.add(a)
                for t, pc in list(flows[a].calls.items()):
                    attempt(t, "high" if grade[a] == "high" else grade[a], "called at %08X" % pc, False)

    attempt(BASE, "high", "the file starts here", False)
    grow()
    while True:                                  # addresses that code takes, then addresses in data, then what is only shaped like code
        before = len(flows)
        for a in list(flows):
            for t, pc in list(flows[a].addresses.items()):
                attempt(t, "medium", "address loaded at %08X" % pc, True)
        grow()
        for o in range(BASE, im.end - 3, 4):
            if o not in ops and o not in pool:
                t = im.fold(im.long(o))
                if t is not None:
                    attempt(t, "medium", "address in data at %08X" % o, True)
        grow()
        if len(flows) == before:
            break
    # Gaps between known code only: in the data area a chance hit would be worse than an honest unknown.
    part = {}                                    # entry -> the function it belongs to
    known = sorted(ops)
    for i in range(len(known) - 1):
        a, b = known[i] + 2, known[i + 1]
        if 2 < b - a <= 0x4000:
            x = a
            while x < b - 2:
                if x not in ops and x not in pool and starts_like_code(im, x) and im.half(x) != 0x0009:
                    host = starts[bisect.bisect_right(starts, x) - 1] if starts and x >= starts[0] else None
                    if host in flows and flows[host].open_switch:      # a case of a jump that this tool cannot read
                        if attempt(x, "medium", "case of an unread switch", False):
                            part[x] = host
                    else:
                        attempt(x, "low", "code shape between known code", False)
                x += 2
    grow()
    first = {}                                   # entries that run into each other's code are one function
    for a in sorted(flows):
        if a in listed or a in part:
            continue
        for x in flows[a].ops:
            part.setdefault(a, first[x]) if x in first else first.setdefault(x, a)
    def owner_of(a):
        while a in part:
            a = part[a]
        return a

    # 2. references to what is left
    refs = {}
    for a, f in flows.items():
        for t, pc in f.addresses.items():
            refs.setdefault(t, ("code", pc))
        for t in f.pools:
            refs.setdefault(t, ("code", a))
    for o in range(BASE, im.end - 3, 4):
        if o not in ops and o not in pool:
            t = im.fold(im.long(o))
            if t is not None and (t & 3 == 0 or refs.get(o)):
                refs.setdefault(t, ("data", o))
    marks = sorted(refs)

    left = [not covered[i] and BASE + i not in ops and BASE + i - 1 not in ops and BASE + i not in pool for i in range(size)]
    free = runs(left, BASE)
    looks = Looks(im, listed)
    windows = looks.calibrate(matched, tables)

    # 3. a class for every uncovered byte
    label = {}

    def put(s, e, row):
        if s < e:
            label[s] = (e, row)

    for s, e in runs([not c for c in covered], BASE):
        i = s
        while i < e:                             # code and pools
            def tag(x):
                if x in ops or x - 1 in ops:
                    return "code", ops.get(x, ops.get(x - 1))
                return ("pool", pool[x]) if x in pool else None
            t, j = tag(i), i + 1
            while j < e and tag(j) == t:
                j += 1
            if t:
                owner = owner_of(t[1])
                known_name = listed.get(owner)
                put(i, j, (t[0], "catalogued" if known_name else "new", grade[t[1]],
                           "%s %08X" % (known_name[1] if known_name else "new function", owner) +
                           ("" if known_name else ", " + why[owner])))
            i = j
    for s, e in free:
        i = s
        while i < e:                             # long runs of one nonzero halfword
            if i % 2 == 0 and i + 2 <= e and im.half(i) not in (0,):
                j = i
                while j + 2 <= e and im.half(j) == im.half(i):
                    j += 2
                if j - i >= 256:
                    put(i, j, ("padding", "fill", "high", "%d bytes of one 16-bit value" % (j - i)))
                    i = j
                    continue
            if e - i < 32:
                rest = im.data[i - BASE:e - BASE]
                halves = {im.half(x) for x in range(i, e - 1, 2)} if i % 2 == 0 and e % 2 == 0 else set()
                filler = not any(rest) or bool(halves) and halves <= {0, 0x0009, 0xEEEE}
                after_code = i > BASE and (i - 1 in pool or i - 2 in ops or covered[i - 1 - BASE])
                if filler and after_code and i not in refs:
                    put(i, e, ("padding", "alignment", "high" if e % 4 == 0 else "medium", "filler between code"))
                    break
            k = bisect.bisect_right(marks, i)
            stop = min(e, marks[k] if k < len(marks) else e)
            # a fill run may begin inside this object
            origin = marks[k - 1] if k else BASE
            source = refs.get(origin)
            j = text_end(im.data, i - BASE, e - BASE)
            if j is not None and (i in refs or i % 4 == 0):
                end = j + BASE
                pad = end
                while pad < e and pad % 4 and not im.data[pad - BASE]:
                    pad += 1
                put(i, pad, ("strings", "text", "high" if i in refs else "medium",
                             "%s %08X" % (refs[i][0], refs[i][1]) if i in refs else "text only"))
                i = pad
                continue
            # up to the next reference, the next string or the next window
            stop = min(stop, i + WINDOW * 2)
            for x in range(i + 4 & -4, stop, 4):
                if text_end(im.data, x - BASE, e - BASE) is not None and im.data[x - 1 - BASE] == 0:
                    stop = x
                    break
            for x in range(i + 2 & -2, stop - 1, 2):
                if im.half(x) and x + 256 <= e and all(im.half(y) == im.half(x) for y in range(x, x + 256, 2)):
                    stop = x
                    break
            like_code = (any(im.data[i - BASE:stop - BASE])
                         and not any(r[0] <= i < r[1] and r[5] for r in declarations)
                         and looks.score(max(s + 1 & -2, min(i & -2, e - WINDOW * 2 & -2)), e) >= looks.limit)
            if like_code:
                put(i, stop, ("unknown", "reads like code", "-", "no clean flow found"))
            elif source is None or origin < s:
                put(i, stop, ("data", kind_of(im, i, stop), "low", "nothing points into it"))
            else:
                near = i - origin < NEAR
                put(i, stop, ("data", kind_of(im, i, stop), "high" if source[0] == "code" and near else "medium",
                              "%s %08X%s" % (source[0], source[1], "" if near else ", over 4 KB in")))
            i = stop

    rows = []
    for s in sorted(label):
        e, (cls, kind, conf, reason) = label[s]
        if rows and rows[-1][1] == s and rows[-1][2:5] == [cls, kind, conf] and (cls not in ("code", "pool") or rows[-1][5] == reason):
            rows[-1][1] = e
            rows[-1][6] += rows[-1][5] != reason
        else:
            rows.append([s, e, cls, kind, conf, reason, 0])
    total = size - sum(covered)
    if sum(e - s for s, e, *_ in rows) != total or any(a[1] > b[0] for a, b in zip(rows, rows[1:])):
        raise ValueError("rows do not cover the missing bytes exactly")
    new = sorted(a for a in flows if a not in listed and a not in part)
    return dict(image=im, rows=rows, flows=flows, new=new, grade=grade, why=why, rejected=rejected, covered=covered,
                windows=windows, listed=listed, looks=looks, matched=matched)


def extent(f):
    """End of the unbroken instructions from the entry on. Pools and cases behind a pool are not in it."""
    x = f.entry
    while x in f.ops:
        x += 2
    return x


def shape(im, f):
    """The function's instructions with every address and distance masked"""
    out = []
    for x in sorted(f.ops):
        w = im.half(x)
        t = w >> 12
        out.append((x - f.entry, w & 0xFF00 if t in (9, 0xD) or w >> 8 in (0xC7, 0x89, 0x8B, 0x8D, 0x8F)
                    else w & 0xF000 if t in (0xA, 0xB) else w))
    return tuple(out)


def control(res):
    """How the method does on what is already proven: matched functions decode cleanly, and matched code windows look like code"""
    im, tried, clean = res["image"], 0, 0
    inside = lambda a: any(s <= a < e for s, e in res["matched"])
    for a in res["listed"]:
        if res["listed"][a][0] and inside(a):
            tried += 1
            clean += Flow(im, a, res["listed"]).clean()
    return tried, clean


def share(res, units, rows=()):
    """(matched code, all code, data in units or declared, all data). Unknown counts as code, so the code share is never too high."""
    n = Counter()
    for s, e, cls, *_ in res["rows"]:
        n[cls] += e - s
    code, data = exact_count.count(units)
    every = [(s, e) for s, e, cls, *_ in res["rows"] if cls in ("data", "strings")]
    open_ = sum(e - s for s, e in declared.minus(every, [r[:2] for r in rows]))
    total = data + n["data"] + n["strings"]
    return code, code + n["code"] + n["pool"] + n["unknown"], total - open_, total


def regions(res, least=1024):
    """The big stretches without code: (start, end, bytes of each class), in address order"""
    out = []
    for s, e, cls, *_ in res["rows"]:
        if cls in ("code", "pool"):
            continue
        if not out or out[-1][1] != s:
            out.append([s, e, Counter()])
        out[-1][1] = e
        out[-1][2][cls] += e - s
    return [x for x in out if x[1] - x[0] >= least]


def table(game, res):
    size = len(res["image"].data)
    by = defaultdict(Counter)
    for s, e, cls, kind, conf, *_ in res["rows"]:
        by[cls, kind if cls in ("code", "pool") else ""][conf] += e - s
    lines = []
    for cls in CLASSES:
        for (c, kind), n in sorted(by.items()):
            if c == cls:
                lines.append((game, cls, kind or "all", n["high"], n["medium"], n["low"], n["-"], sum(n.values())))
    if sum(x[-1] for x in lines) != size - sum(res["covered"]):
        raise ValueError("class totals disagree with the missing bytes")
    return lines


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--write", action="store_true", help="save the lists in build/classify/")
    args = parser.parse_args()
    out, shares, names = {}, {}, {}
    for game in ("ct1",):
        folder = ROOT / (game + "-us")
        data = (folder / "1ST_READ.BIN").read_bytes()
        if len(data) != common.SIZES[game]:
            parser.error(f"{folder}/1ST_READ.BIN is not the US file")
        units = exact_count.units(str(folder))
        names[game] = {int(r[0], 16): r[1] for r in map(str.split, open(folder / "symbols.txt")) if r and r[0][0] != "#"}
        rows = declared.load(folder, len(data))
        out[game] = analyse(data, functions(folder), units, rows)
        shares[game] = share(out[game], units, rows)
    summary = ["game\tclass\tkind\thigh\tmedium\tlow\tungraded\tbytes"]
    for game, res in out.items():
        summary += ["\t".join(map(str, r)) for r in table(game, res)]
    print("\n".join(summary))
    detail = {}
    files = {"classes.tsv": summary}
    for game, (code, codes, tables, all_tables) in shares.items():
        print(f"{game}: matched code {code:,} of {codes:,} ({100 * code / codes:.1f}%), data in units or declared {tables:,} of {all_tables:,} ({100 * tables / all_tables:.1f}%)")
    for game, res in out.items():
        tried, clean = control(res)
        print(f"{game}: {clean} of {tried} catalogued starts inside matched units decode cleanly; "
              f"look limit {res['looks'].limit:.3f} from {res['windows'][0]} matched code windows, "
              f"{res['windows'][2]} of {res['windows'][1]} matched data windows pass it")
        lines = ["start\tend_exclusive\tbytes\tclass\tkind\tconfidence\tevidence"]
        for s, e, cls, kind, conf, reason, more in res["rows"]:
            lines.append(f"{s:08X}\t{e:08X}\t{e - s}\t{cls}\t{kind}\t{conf}\t{reason}" + (f" and {more} more" if more else ""))
        detail[f"{game}-classes.tsv"] = lines
        lines = ["start\tend_exclusive\tbytes\tstrings\tdata\tpadding\tunknown"]
        for s, e, n in regions(res):
            lines.append("\t".join([f"{s:08X}", f"{e:08X}", str(e - s)] + [str(n[c]) for c in ("strings", "data", "padding", "unknown")]))
        files[f"{game}-regions.tsv"] = lines
        lines = ["start\tcode_end\tcode_bytes\tconfidence\tevidence\tname"]
        for a in res["new"]:
            e = extent(res["flows"][a])
            lines.append(f"{a:08X}\t{e:08X}\t{e - a}\t{res['grade'][a]}\t{res['why'][a]}\t{names[game].get(a, '-')}")
        files[f"{game}-new-functions.tsv"] = lines
        lines = ["start\tbytes\tsymbol\treason"] + [f"{a:08X}\t{n}\t{name}\t{r}" for a, n, name, r in res["rejected"]]
        detail[f"{game}-not-code.tsv"] = lines
        print(f"{game}: {len(res['rows'])} rows, {len(res['new'])} new entries, "
              f"{len(res['rejected'])} uncovered catalogued functions that do not decode")
    if args.write:
        for name, lines in files.items():
            common.save(ROOT / "build/classify" / name, ("\n".join(lines) + "\n").encode())
        for name, lines in detail.items():
            common.save(ROOT / "build/classify" / name, ("\n".join(lines) + "\n").encode())


if __name__ == "__main__":
    main()
