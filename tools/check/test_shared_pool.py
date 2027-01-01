"""Synthetic SHC units. The retained function loads a word after a C body."""
import importlib.util
from pathlib import Path
import struct
import sys
import tempfile
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/check'))
import exact_count


def builder(game):
    path = ROOT / (game + '-us/tools/1-2-baseline/fill.py')
    spec = importlib.util.spec_from_file_location('test_fill_' + game, path)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


BASE = exact_count.BASE
TABLE = 'F 0C010000 8 kept\nF 0C010008 6 compiled\nD 0C010014 4 end\n'
# Both loads reach +16. The two bytes before it are alignment.
IMAGE = struct.pack('<10H', 0xd003, 0x000b, 9, 0, 0xd101, 0x000b, 9, 0xeeee, 17, 0)
SOURCE = """_kept: ; function: kept
          RTS
          NOP
_compiled: ; function: compiled
          MOV.L       Lpool,R1
          RTS
          NOP
          .ALIGN      4
Lpool:
          .DATA.L     17
"""


class SharedPool(unittest.TestCase):
    def render(self, game, src):
        mod = builder(game)
        mod._ORIG[:] = [IMAGE, BASE]
        mod.UNIT_END = BASE + len(IMAGE)
        table = [(BASE, 'kept'), (BASE + 8, 'compiled'), (BASE + 20, 'end')]
        with patch.object(mod, 'func_table', return_value=table), \
                patch.object(mod, 'name_addr', return_value={n: a for a, n in table}), \
                patch('builtins.open', unittest.mock.mock_open(read_data=TABLE)):
            lines, raws = mod.asmfunc_replace(src.splitlines(True), ['kept'])
            lines = mod.asmfunc_pools(lines, raws, BASE, mod.UNIT_END)
            return ''.join(mod.layout(lines, BASE, mod.UNIT_END, False, 'code'))

    def test_shared_pool_preserves_compiler_operand_and_body(self):
        for game in ('ct1',):
            with self.subTest(game=game):
                text = self.render(game, SOURCE.replace('17', '23'))
                self.assertIn('MOV.L       Lpool,R1', text)
                self.assertIn('.DATA.L     23', text)
                self.assertEqual(text.count(';@RAW'), 1)

    def test_pool_gap_must_not_replace_missing_delay_slot(self):
        for game in ('ct1',):
            with self.subTest(game=game), self.assertRaisesRegex(SystemExit, 'missing compiled instruction'):
                self.render(game, SOURCE.replace('          NOP\n          .ALIGN', '          .ALIGN'))

    def test_alias_cannot_hide_missing_code(self):
        aliased = SOURCE.replace('function: compiled', 'function: alias')
        for game in ('ct1',):
            with self.subTest(game=game), self.assertRaisesRegex(SystemExit, 'missing compiled instruction'):
                self.render(game, aliased.replace('          NOP\n          .ALIGN', '          .ALIGN'))

    def test_later_pool_reuses_retained_word_with_compiler_operand(self):
        # The first compiler pool reaches +12, then the second reaches
        # the retained word at +16 and a new adjacent word at +20.
        for game in ('ct1',):
            mod = builder(game)
            mod._ORIG[:] = [struct.pack('<12H', 0xd002, 0xd103, 0xd203, 0x000b, 9, 0xeeee,
                                         41, 0, 42, 0, 43, 0), BASE]
            lines = """_body: ; function: body
          MOV.L       L1,R0
          MOV.L       L2,R1
          MOV.L       L2+4,R2
          RTS
          NOP
L1:
          .DATA.L     41
L2:
          .DATA.L     _symbol,43
""".splitlines(True)
            raws = [('_earlier', BASE-8, BASE, [(BASE-8, BASE+16, 4)], BASE)]
            with patch.object(mod, 'func_table', return_value=[(BASE, 'body'), (BASE+24, 'next')]):
                result, left = mod._asmfunc_pools(lines, raws, BASE, BASE+24)
                self.assertFalse(left)
                text = ''.join(mod.layout(result, BASE, BASE+24, False, 'code'))
                self.assertIn('L1+4,R1', text)
                self.assertIn('.DATA.L     _symbol', text)
                self.assertIn('.DATA.L     43', text)

    def test_overlapping_operands_must_not_drop_an_expression(self):
        for game in ('ct1',):
            mod = builder(game)
            mod._ORIG[:] = [struct.pack('<10H', 0xd002, 0xd103, 0x9205, 0x000b, 9, 0xeeee,
                                         41, 0, 42, 0), BASE]
            lines = """_body: ; function: body
          MOV.L       L1,R0
          MOV.L       L2,R1
          MOV.W       L3,R2
          RTS
          NOP
L1:
          .DATA.L     41
L2:
          .DATA.L     42
L3:
          .DATA.W     123
""".splitlines(True)
            raws = [('_earlier', BASE-8, BASE, [(BASE-8, BASE+16, 4), (BASE-6, BASE+18, 2)], BASE)]
            with patch.object(mod, 'func_table', return_value=[(BASE, 'body'), (BASE+20, 'next')]):
                with self.assertRaisesRegex(SystemExit, 'overlapping compiler operands'):
                    mod._asmfunc_pools(lines, raws, BASE, BASE+20)

    def test_kept_pool_is_never_credited_to_c(self):
        with tempfile.TemporaryDirectory() as folder:
            tree = Path(folder)
            (tree / 'src').mkdir()
            (tree / 'functions.txt').write_text(TABLE)
            (tree / '1ST_READ.BIN').write_bytes(IMAGE)
            (tree / 'src/sample.c').write_text('/* @unit 0C010000-0C010014 +asmfunc=kept */\n')
            self.assertEqual(exact_count.count(exact_count.units(tree)), (8, 0))

    def test_loads_after_missing_pool_are_not_yet_at_their_final_addresses(self):
        # An earlier pool is still missing before b. Two literal halfwords
        # happen to look like loads to the same address, using the expected registers.
        for game in ('ct1',):
            mod = builder(game)
            mod._ORIG[:] = [struct.pack("<18H", 0xd001, 11, 9, 0xeeee, 0xd103, 0xd203,
                                         0xd002, 0xd103, 0xd203, 11, 9, 0xeeee, 1, 0, 2, 0, 3, 0), BASE]
            lines = """_a: ; function: a
          MOV.L       L1,R0
          RTS
          NOP
_b: ; function: b
          MOV.L       L1+4,R0
          MOV.L       L1+8,R1
          MOV.L       L1+12,R2
          RTS
          NOP
L1:
          .DATA.L     H'D203D103
          .DATA.L     1
          .DATA.L     2
          .DATA.L     3
""".splitlines(True)
            with patch.object(mod, "func_table", return_value=[(BASE, "a"), (BASE+12, "b"), (BASE+36, "end")]):
                output, left = mod._asmfunc_pools(lines, [], BASE, BASE+36)
            self.assertFalse(left)
            text = "".join(output)
            self.assertLess(text.index("H'D203D103"), text.index("_b:"))
            self.assertEqual(text.count(".DATA.L"), 4)
