"""Offline fixtures for the declared data. Made-up images, no game bytes."""
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import classify as c
import declared as d
from test_classify import FUNCS, UNITS, build

B = c.BASE
SPLIT = Path(__file__).resolve().parents[2] / "ct1-us/tools/1-2-baseline/split_asm.py"


def rows(*lines):
    return "\n".join("\t".join(x) for x in [d.COLUMNS, *lines]) + "\n"


def row(a, b, kind="values", user="0C010000", link="direct", note=""):
    return "%08X" % (B + a), "%08X" % (B + b), kind, user, link, note


class DeclaredTest(unittest.TestCase):
    def analyse(self, image, declarations=()):
        return c.analyse(bytes(image), FUNCS, UNITS, declarations)

    def image(self):
        """test_classify's image: text at 1000, floats at 1100, then an object that only a pointer in the floats' object names"""
        im = bytearray(build())
        struct.pack_into("<2I", im, 0x1200, 0, 0)                # test_classify's pointers to code
        struct.pack_into("<I", im, 0x11FC, B + 0x1400)
        struct.pack_into("<8I", im, 0x1400, *range(1, 9))
        return im

    def test_trace_follows_code_then_pointers(self):
        found = d.trace(self.analyse(self.image()), UNITS)
        at = lambda x: next((r for r in found if r[0] <= B + x < r[1]), None)
        self.assertEqual(("direct", "strings"), (at(0x1000)[4], at(0x1000)[2].split("+")[0]))
        self.assertIsNotNone(at(0x1400))
        self.assertIsNone(at(0x2000))                            # the fill is not data
        im = self.image()
        struct.pack_into("<I", im, 0x11FC, 0xAC010000 + 0x1400)     # not how the game is linked
        whole = d.trace(self.analyse(im), UNITS)
        self.assertEqual([r[4] for r in whole if r[0] <= B + 0x1400 < r[1]], ["direct"])     # part of the floats' object

    def test_what_nothing_leads_to_is_left_out(self):
        im = self.image()
        found = d.trace(self.analyse(im), UNITS)
        self.assertTrue(all(r[0] >= B + 0x1000 for r in found))
        res = self.analyse(im)
        self.assertEqual([], d.verify(found, UNITS, res))
        lost = [(B + 0xA20, B + 0xA40, "values", "0C010000", "direct", "")]
        self.assertIn("no code leads to", d.verify(lost, UNITS, res)[0])

    def test_wrong_rows_show(self):
        im = self.image()
        res = self.analyse(im)
        check = lambda *r: "\n".join(d.verify(d.parse(rows(r), 0x3000), UNITS, res))
        self.assertEqual("", check(*row(0x2000, 0x3000, "fill:FFFD", "-", "-", "x")))
        self.assertIn("not that fill", check(*row(0x1F00, 0x3000, "fill:FFFD", "-", "-", "x")))
        self.assertIn("reads as code", check(*row(0xA00, 0xA0A, "values", "-", "-", "x")))
        struct.pack_into("<3H", im, 0x1500, 0x4F26, 0x000B, 0x0009)
        res = self.analyse(im)
        self.assertIn("function seems to end at 0C011500", check(*row(0x1400, 0x1600, "values", "-", "-", "x")))

    def test_units_win(self):
        r = d.parse(rows(row(0x1000, 0x1100), row(0x1100, 0x1200), row(0x2000, 0x3000, "fill:FFFD", "-", "-", "x")), 0x3000)
        self.assertEqual((0x200, 0x1000), d.count(r, []))
        units = [("a", B, B + 0xA00, (B + 0x1080, B + 0x1120)), ("b", B + 0x2FF0, B + 0x3000, None)]
        self.assertEqual((0x160, 0xFF0), d.count(r, units))
        self.assertEqual([(0, 2), (4, 6), (9, 10)], d.minus([(0, 10)], [(6, 9), (2, 4)]))

    def test_looks_do_not_overrule_a_note(self):
        """With a limit that calls everything code, only the row that a person read stays data. A limit is a guess from samples."""
        class All(c.Looks):
            def calibrate(self, code, data):
                self.limit = 0
                return 0, 0, 0
        at = lambda res: next(r[2] for r in res["rows"] if r[0] <= B + 0x1404 < r[1])
        declared = lambda note: d.parse(rows(row(0x1400, 0x1420, note=note)), 0x3000)
        real, c.Looks = c.Looks, All
        try:
            self.assertEqual("unknown", at(self.analyse(self.image(), declared(""))))
            self.assertEqual("data", at(self.analyse(self.image(), declared("read by hand"))))
        finally:
            c.Looks = real

    def test_notes_survive_a_new_trace(self):
        hand = (4, 8, "values", "-", "-", "read by hand")
        self.assertEqual([(0, 4, "zeros"), hand, (8, 12, "zeros")], d.merge([(0, 12, "zeros")], [hand]))

    def test_bad_files(self):
        for bad in ([row(0, 4), row(2, 6)], [row(4, 8), row(0, 4)], [row(1, 4)], [row(0, 0x4000)], [row(0, 4, "bytes")],
                    [row(0, 4, "values+strings")], [row(0, 4, user="-", link="-")], [row(0, 4, link="-")], [row(0, 4)[:5]]):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                d.parse(rows(*bad), 0x3000)
        with self.assertRaises(ValueError):
            d.parse("no header\n", 0x3000)

    def test_committed_file(self):
        root = Path(__file__).resolve().parents[2]
        for game, size in d.common.SIZES.items():
            d.load(root / (game + "-us"), size)
        self.assertGreater(sum(e - s for s, e, *_ in d.load(root / "ct1-us", d.common.SIZES["ct1"])), 800000)

    def test_split_cuts_at_the_edges(self):
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp)
            image = bytes(range(64)) + b"\xfd\xff" * 32
            (tmp / "x.bin").write_bytes(image)
            (tmp / "functions.txt").write_text("F 0c010000 16 first\nD 0c010018 0 data_0c010018\n")
            (tmp / "data.tsv").write_text(rows(row(0x10, 0x20), row(0x20, 0x30), row(0x40, 0x80, "fill:FFFD", "-", "-", "x")))
            subprocess.run([sys.executable, "-I", str(SPLIT), str(tmp / "x.bin"), "0C010000", str(tmp / "functions.txt"), str(tmp)],
                           check=True, capture_output=True)
            files = (tmp / "objects.txt").read_text().split()
            self.assertEqual(["0c010000_first", "0c010010_declared_0c010010", "0c010018_data_0c010018", "0c010030_after_0c010030",
                              "0c010040_declared_0c010040"], [f[:-4] for f in files])
            out = b""
            for f in files:
                for line in (tmp / "asm" / f).read_text().splitlines():
                    w = line.split()
                    if w[0] == ".DATA.W":
                        out += struct.pack("<H", int(w[1][2:], 16))
                    elif w[0] == ".DATAB.W":
                        n, v = w[1].split(",H'")
                        out += struct.pack("<H", int(v, 16)) * int(n)
            self.assertEqual(image, out)
            self.assertIn(", declared data", (tmp / "asm" / files[2]).read_text().splitlines()[0])
            self.assertNotIn("declared data", (tmp / "asm" / files[3]).read_text().splitlines()[0])


if __name__ == "__main__":
    unittest.main()
