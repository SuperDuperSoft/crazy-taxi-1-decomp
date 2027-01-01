import unittest

import asmwitness as w


class WitnessTest(unittest.TestCase):
    def test_pairs_of_the_second_bank_show_nothing(self):
        """SHC 5.1r10 writes FMOV XD8,@-R4 to XD14 for _builtin_st_ext; DR8 to DR14 it never does."""
        self.assertEqual([], w.witnesses([0xF3FD, 0xF4FB, 0xF49B, 0xF3FD]))
        self.assertTrue(w.witnesses([0xF3FD, 0xF4CB, 0xF3FD]))
        self.assertEqual([], w.witnesses([0xF3FD, 0xF3FD, 0xF4CB]))

    def test_operands(self):
        self.assertEqual([], w.witnesses([0xF1FD, 0xF1ED]))              # FTRV XMTRX,FV0; FIPR FV4,FV0
        self.assertTrue(w.witnesses([0xF5FD]))                           # FTRV XMTRX,FV4
        self.assertTrue(w.witnesses([0xF0ED]))                           # FIPR FV0,FV0
        self.assertTrue(w.witnesses([0x6018]))                           # SWAP.B R1,R0

    def test_bank_switch(self):
        """SHC's builtins load FR0 to FR15 or store FR15 to FR0 between two FRCHG; the game's code arrives as a tuple."""
        load = [0xFBFD] + [0xF049 | n << 8 for n in range(16)] + [0xFBFD]
        save = [0xFBFD] + [0xF40B | n << 4 for n in range(15, -1, -1)] + [0xFBFD]
        for ops in (load, save):
            self.assertEqual([], w.witnesses(tuple(ops) + (0x000B, 0x0009)))
            self.assertTrue(w.witnesses(tuple(ops[:5] + ops[6:])))                # one move less
        self.assertTrue(w.witnesses(tuple(load[:-1]) + (0x000B, 0xFBFD)))        # the switch back in the slot of the RTS

    def test_return_slot(self):
        store = (0xF058, 0xF40A)                                                 # FMOV.S @R5,FR0; FMOV.S FR0,@R4
        self.assertTrue(w.witnesses(store + (0x000B, 0x0009)))
        self.assertTrue(w.witnesses(store + (0x0009, 0x000B, 0x0009)))
        self.assertEqual([], w.witnesses((0xF058, 0x000B, 0xF40A)))              # filled
        self.assertEqual([], w.witnesses((0x2F46, 0x7FFC) + store + (0x000B, 0x0009)))       # a frame: may be built without optimization
        self.assertTrue(w.witnesses((0x8B00, 0xF058, 0xF40A, 0x000B, 0x0009)))               # BF to the store
        self.assertEqual([], w.witnesses(store + (0x8B00, 0xF40A, 0x000B, 0x0009)))          # BF to the return


if __name__ == "__main__":
    unittest.main()
