"""Offline fixtures for the byte classes. Made-up images, no game bytes."""
import random
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import classify as c

B = c.BASE


def build():
    """A matched caller, a new callee, a filler gap, text, floats, a fill run and a pointer table to a second new function"""
    im = bytearray(0x3000)

    def half(at, *ws):
        struct.pack_into("<%dH" % len(ws), im, at, *ws)

    def long(at, *ws):
        struct.pack_into("<%dI" % len(ws), im, at, *ws)

    # matched code: enough of it to teach the look test. jsr through a pool, then loads of the data addresses
    for k in range(40):
        at = k * 0x40
        # sts.l pr; mov.l @(pc),r3; jsr @r3; nop; mov.l @(pc),r4; mov.l @r4,r0; lds.l @r15+,pr; rts; nop
        half(at, 0x4F22, 0xD307, 0x430B, 0x0009, 0xD406, 0x6042, 0x4F26, 0x000B, 0x0009)
        for x in range(at + 0x12, at + 0x20, 2):
            half(x, 0x0009)
        long(at + 0x20, 0x8C010000 + 0xA00, 0x8C010000 + (0x1000 if k % 2 else 0x1100))
        for x in range(at + 0x28, at + 0x40, 2):
            half(x, 0x0009)
    half(0xA00, 0x7FFC, 0xE000, 0x7F04, 0x000B, 0x0009)          # new callee, 10 bytes, then filler
    half(0xA0A, 0x0009, 0x0009, 0x0009)
    im[0x1000:0x1010] = b"HELLO THERE %d\n\0"
    rnd = random.Random(1)
    long(0x1100, *[struct.unpack("<I", struct.pack("<f", rnd.uniform(-90, 90)))[0] for _ in range(64)])
    long(0x1200, 0x8C010000 + 0xA10, 0x8C010000 + 0xA10)
    half(0xA10, 0x4F22, 0xE001, 0x4F26, 0x000B, 0x0009)          # reached only through the table
    half(0x2000, *[0xFFFD] * 0x800)
    return bytes(im)


FUNCS = [(B + k * 0x40, 0x28, "f%d" % k) for k in range(40)]
UNITS = [("a", B, B + 0xA00, None)]


class ClassifyTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.res = c.analyse(build(), FUNCS, UNITS)

    def at(self, offset):
        return next(r for r in self.res["rows"] if r[0] <= B + offset < r[1])

    def test_every_missing_byte_once(self):
        self.assertEqual(sum(e - s for s, e, *_ in self.res["rows"]), 0x3000 - 0xA00)
        c.table("ct1", self.res)

    def test_called_and_pointed_functions(self):
        self.assertEqual(self.res["new"], [B + 0xA00, B + 0xA10])
        self.assertEqual(self.at(0xA00)[2:5], ["code", "new", "high"])
        self.assertEqual(self.at(0xA10)[2:5], ["code", "new", "medium"])

    def test_filler_text_floats_fill(self):
        self.assertEqual(self.at(0xA0A)[2:4], ["padding", "alignment"])
        self.assertEqual(self.at(0x1000)[2:5], ["strings", "text", "high"])
        self.assertEqual(self.at(0x1100)[2:5], ["data", "floats", "high"])
        self.assertEqual(self.at(0x2000)[2:4], ["padding", "fill"])

    def test_catalogued_data_is_rejected(self):
        res = c.analyse(build(), FUNCS + [(B + 0x1140, 16, "bogus")], UNITS)
        self.assertEqual([r[2] for r in res["rejected"]], ["bogus"])

    def test_entries_that_share_code_are_one_function(self):
        im = bytearray(build())
        struct.pack_into("<5H", im, 0x9C0 + 0x2A, 0x0009, 0x0009, 0x0009, 0x0009, 0x0009)
        struct.pack_into("<2I", im, 0x1200, 0x8C010A10, 0x8C010A12)      # the second points past the first instruction
        struct.pack_into("<H", im, 0xA12, 0x7FFC)
        res = c.analyse(bytes(im), FUNCS, UNITS)
        self.assertEqual(res["new"], [B + 0xA00, B + 0xA10])

    def test_unknown_counts_as_code(self):
        code, codes, data, tables = c.share(self.res, UNITS)
        self.assertEqual((code, data), (0xA00, 0))
        self.assertEqual(codes, 0xA00 + 20)
        self.assertGreaterEqual(tables, 0x100)

    def test_branch_into_a_delay_slot_goes_on_after_it(self):
        # bt slot; bra out; slot: nop; mov #1,r0; out: rts; nop
        flow = c.Flow(c.Image(struct.pack("<7H", 0x8900, 0xA001, 0x0009, 0xE001, 0x000B, 0x0009, 0x0009)), B)
        self.assertIn(B + 6, flow.ops)
        self.assertEqual(c.extent(flow), B + 12)

    def test_no_text_from_numbers(self):
        self.assertIsNone(c.text_end(b"\x3f\x80\0\0", 0, 4))
        self.assertIsNone(c.text_end(b"\xc3\xa1\xb2\xb1\0", 0, 5))

    def test_switch_table_ends_at_first_case(self):
        # mova table,r0; mov.w @(r0,r1),r0; braf r0; nop; table: 2 entries; two cases that return
        im = bytearray(64)
        struct.pack_into("<10H", im, 0, 0xC701, 0x001D, 0x0023, 0x0009, 4, 8, 0x000B, 0xE001, 0x000B, 0xE002)
        flow = c.Flow(c.Image(bytes(im)), B)
        self.assertTrue(flow.clean())
        self.assertEqual({p for p in flow.pools}, {B + 8, B + 10})
        self.assertIn(B + 18, flow.ops)


if __name__ == "__main__":
    unittest.main()
