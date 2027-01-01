"""Look for proof of assembly in the files whose origin is open (asmshare.py --list): instructions no Dreamcast SHC is known to write from C.

usage: python3 -I tools/check/asmwitness.py     (repo root, needs the game's 1ST_READ.BIN)

The rules are a part of those in shckit's docs/inspect.md by reshaped (https://github.com/reshaped/shckit, commit 02d9f11); their names are
printed. `frchg-moves` and `unfilled-return` are ours, see docs/assembly-origin.md. Our own code, read from the game's halfwords. A function without a witness is not C because of that; it is only not shown.
The `fschg` rules follow no branches here, so look at the function before you use it.
"""
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/check"))
from asmshare import UNIT, files  # noqa: E402

BASE = 0x0C010000


def one(op):
    """The rule that this instruction breaks by itself, or None."""
    top, n, low = op >> 12, op >> 8 & 15, op & 255
    if top == 15 and low == 0xED and (n >> 2, n & 3) != (0, 1):
        return f"fipr-registers: FIPR FV{(n & 3) * 4},FV{(n >> 2) * 4}"
    if op & 0xF3FF == 0xF1FD and op != 0xF1FD:
        return f"ftrv-registers: FTRV XMTRX,FV{(n >> 2) * 4}"
    if op & 0xF1FF == 0xF0FD and n:
        return f"fsca-registers: FSCA FPUL,DR{n}"
    if top == 4 and low in (0x24, 0x25):
        return "rotcl, rotcr"
    if top == 6 and op & 15 in (8, 9):
        return "swap"
    if top == 3 and op & 15 in (5, 13):
        return "dmuls, dmulu"
    if top == 0 and low in (0x93, 0xA3, 0xB3, 0xC3):
        return "movca, cache-line"
    if op == 0x0058 or (top == 2 and op & 15 == 12):
        return "sett, cmp-str"
    return None


def witnesses(ops):
    """All rules that a function's halfwords break."""
    found, pairs = set(), False
    for op in ops:
        rule = one(op)
        if rule:
            found.add(rule)
        if op == 0xF3FD:
            pairs = not pairs
        elif pairs and op >> 12 == 15 and 6 <= op & 15 <= 11:
            if (op >> (8 if op & 15 in (6, 8, 9) else 4) & 15) in (8, 10, 12, 14):       # not XD8 to XD14: SHC's builtins move those
                found.add("fschg-pairs: FMOV of DR8 to DR14 after FSCHG")
        elif pairs and op & 0xF00F == 0xF00C:
            found.add("fschg-register-moves: FMOV between registers after FSCHG")
    if bank(ops):
        found.add("frchg-moves: FRCHG around other code than the 16 moves of a builtin")
    if unfilled(ops):
        found.add("unfilled-return: a float store or register move before an empty return slot")
    return sorted(found)


def store(op):
    """Whether op stores a float through a register."""
    return op >> 12 == 15 and op & 15 in (7, 10, 11)


def bank(ops):
    """SHC writes FRCHG only around the sixteen moves of _builtin_ld_ext or _builtin_st_ext, and never in a delay slot."""
    at = [i for i, op in enumerate(ops) if op == 0xFBFD]
    if not at:
        return False
    if len(at) % 2 or any(i and (ops[i - 1] == 0x000B or ops[i - 1] >> 12 in (10, 11)) for i in at):
        return True
    for first, last in zip(at[::2], at[1::2]):
        inside = list(ops[first + 1:last])
        reg = inside[0] >> 4 & 15 if inside and inside[0] & 15 == 9 else inside[0] >> 8 & 15 if inside else 0
        loads = [0xF009 | n << 8 | reg << 4 for n in range(16)]
        stores = [0xF00B | reg << 8 | n << 4 for n in range(15, -1, -1)]
        if inside not in (loads, stores):
            return True
    return False


def unfilled(ops):
    """A store of a float or a register move, then a return with an empty slot. With optimization SHC moves that instruction into the slot; without,
    it keeps the arguments on the stack. So this asks for a function that reads or writes through R4 to R6 and leaves R15 alone."""
    if any(op >> 12 in (1, 2, 5, 6, 15) and 15 in ((op >> 8 & 15,) if op >> 12 in (1, 2) else (op >> 4 & 15,)) and
           not (op >> 12 == 15 and op & 15 not in (6, 8, 9)) for op in ops) or any(op >> 8 == 0x7F for op in ops):
        return False
    if not any(op >> 12 == 15 and (op & 15 in (8, 9) and op >> 4 & 15 in (4, 5, 6) or op & 15 in (10, 11) and op >> 8 & 15 in (4, 5, 6)) for op in ops):
        return False
    if sum(op == 0x000B for op in ops) != 1:            # shared exits can leave a slot empty (GetCollision2DHeight)
        return False
    reached = set()
    for i, op in enumerate(ops):
        if op >> 8 in (0x89, 0x8B, 0x8D, 0x8F):
            reached.add(i + 2 + ((op & 255) ^ 128) - 128)
        elif op >> 12 == 10:
            reached.add(i + 2 + ((op & 4095) ^ 2048) - 2048)
    for i in range(1, len(ops) - 1):
        if ops[i] == 0x000B and ops[i + 1] == 0x0009:
            before = i - 2 if ops[i - 1] == 0x0009 and i > 1 else i - 1          # inline assembly may end with a NOP that aligns the return
            if (store(ops[before]) or ops[before] & 0xF00F == 0x6003) and not reached & set(range(before + 1, i + 1)):
                return True
    return False


def main():
    game = "ct1"
    image = (ROOT / f"{game}-us/1ST_READ.BIN").read_bytes()
    table = [line.split() for line in (ROOT / f"{game}-us/functions.txt").read_text().split("\n") if line.startswith("F ")]
    functions = [(int(row[1], 16), int(row[2]), row[3]) for row in table]
    for path, size, shown in files(game):
        if shown:
            continue
        unit = UNIT.search((ROOT / path).read_text(encoding="latin1").split("\n", 1)[0])
        start, end = int(unit[1], 16), int(unit[2], 16)
        print(size, path)
        for at, length, name in functions:
            if start <= at < end:
                ops = struct.unpack_from(f"<{length // 2}H", image, at - BASE)
                print(f"    {name:32} {length:5}  {'; '.join(witnesses(ops)) or '-'}")


if __name__ == "__main__":
    main()
