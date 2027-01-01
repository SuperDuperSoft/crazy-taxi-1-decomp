#!/usr/bin/env python3
"""objgap.py <unit.obj> EE: write the filler into the alignment gaps of an object that shc made itself (-goptimize units, +gap=EE).

shc leaves the two bytes between a function's last instruction and its literal pool out of the object. The linker decides what stands there:
Crazy Taxi 1 has 0xEE, ours writes 0. fill.py does this for units compiled to assembly. Only the gap is written. Code and pool stay
exactly as the compiler made them. A gap must be 2 bytes, end on 4 and follow an unconditional branch and its delay slot, where no
instruction can be missing. Any other gap stops the build.

An object is a run of records: type (high bit = last of its type), length, body, checksum (all bytes add up to 0xFF).
Type 0x1C is code or data: 0x80, address (4, big endian), count, bytes.
"""
import sys


def leaves(code):
    """the last two instructions (little endian) are an unconditional branch and its delay slot"""
    if len(code) < 4:
        return False
    op = code[-4] | code[-3] << 8
    return op in (0x000B, 0x002B) or op >> 12 == 0xA or op & 0xF0FF in (0x402B, 0x0023)  # rts, rte, bra, jmp, braf


def record(kind, body):
    r = bytes([kind, len(body) + 3]) + body
    return r + bytes([(0xFF - sum(r)) & 0xFF])


def fill(obj, value):
    out, code, at, end, gaps = bytearray(), b'', 0, None, 0
    while at < len(obj):
        n = obj[at + 1] if at + 1 < len(obj) else 0
        r = obj[at:at + n]
        if n < 3 or len(r) != n or sum(r) & 0xFF != 0xFF:
            sys.exit('[ERROR] objgap.py: no valid record at byte %d' % at)
        if r[0] & 0x7F == 0x1C:
            start, count = int.from_bytes(r[3:7], 'big'), r[7]
            if r[2] != 0x80 or count != n - 9:
                sys.exit('[ERROR] objgap.py: unknown form of the code record at byte %d' % at)
            if end is not None and start != end:
                if start - end != 2 or start % 4 or not leaves(code):
                    sys.exit('[ERROR] objgap.py: %X to %X is no alignment gap' % (end, start))
                out += record(0x1C, r[2:3] + end.to_bytes(4, 'big') + bytes([start - end]) + bytes([value]) * (start - end))
                gaps += 1
            code = (code + r[8:8 + count])[-4:]
            end = start + count
        out += r
        at += n
    if not gaps:
        sys.exit('[ERROR] objgap.py: no gap to fill, drop +gap')
    return bytes(out)


if __name__ == '__main__':
    path, value = sys.argv[1], int(sys.argv[2], 16)
    if value != 0xEE:
        sys.exit('[ERROR] objgap.py: the filler is EE')
    with open(path, 'rb') as f:
        data = fill(f.read(), value)
    with open(path, 'wb') as f:
        f.write(data)
