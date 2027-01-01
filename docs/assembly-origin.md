# Which assembly still needs proof

The goal is the same as in reshaped's [Sonic Adventure 2](https://github.com/reshaped/sonic-adventure-2): assembly stays only where the original was
handwritten, and each piece says how we know. Exact bytes don't show that. Assembly without such proof would count as open.

`python3 -I tools/check/asmshare.py --list` prints the current list from the `ASM:` lines at the top of the files.

## What counts as proof

- Another decomp has the same library file as assembly, or the library names it so.
- An instruction or a use of registers, stack or `FPSCR` that no Dreamcast SHC is known to write from C. The rules, with their evidence, are in
  [shckit's list](https://github.com/reshaped/shckit/blob/02d9f1191426d38fb9c230a2293a36f8ed3e3996/docs/inspect.md#the-rules).

These don't count: C that failed to match, filler between functions, an empty delay slot alone, or a neighbour that is assembly.
`PREF`, `LDC`, `STC`, `FRCHG` and `FSCHG` don't count alone either, because the compiler writes them for its builtins. What stands around them can count: see
the next section but one.

## Shown by an instruction (Crazy Taxi 1)

`python3 -I tools/check/asmwitness.py` reads the functions of the open files and prints the rules they break. On 2027-01-01 every function of 21 files
(1,000 bytes) broke one, so these are shown now:

| Rule | What the files hold | SHC from C writes only |
|---|---|---|
| `ftrv-registers` | `FTRV XMTRX,FV4` (the rotations, the matrix products, `nlCalcPoint`, `nlCalcVector`, `nlTranslate`) | `FTRV XMTRX,FV0` |
| `fipr-registers` | `FIPR FV0,FV0` and the like (`nlLength`, `nlScalor`, `nlInnerProduct`, `nlOuterProductLength`, the orthonormal inverse) | `FIPR FV4,FV0` |
| `swap` | `SWAP.B` (`_bfxlu`, whose partner `_bfslu` is assembly in Sonic Adventure 2) | never |

The tool reads pool words as instructions too, so check that the instruction stands in the file. It did in all 21.

`nlLoadMatrix8` and `nlGetMatrix8` were on this list for a while, by mistake. They move XD8 to XD14 between two `FSCHG`, and the rule `fschg-pairs` leaves those out:
SHC 5.1r10 writes the same moves for `_builtin_ld_ext` and `_builtin_st_ext`. They are open.

## Shown by our own two rules (Crazy Taxi 1, 1,390 bytes)

These two are ours, not shckit's. Both are in `asmwitness.py`. They come from the source of [Kodachi](https://github.com/reshaped/kodachi), which rebuilds the
compiler byte for byte, and from test compiles.

**`frchg-moves`: `FRCHG` around anything but the 16 moves of a builtin.** In the source, the later releases write `FRCHG` in two places only
(`src/shcasm/encode/pseudo_move.c`): `_builtin_ld_ext` gives `FRCHG`, 16 loads `@Rn+` into FR0 to FR15, `FRCHG`, and `_builtin_st_ext` gives 16 stores from FR15 to FR0
the same way. Neither can go into a delay slot (`src/shcpep/delay/delay_slot.c`). Test compiles of all matrix builtins agree for 5.0 R26, R28, R31, R32 and
5.1 R1, R3, R4, R8, R11, R13. 5.0 R10 wrote `FSCHG` and pairs instead, and no `FRCHG`. Shown by it: `nlGetMatrix33`, `nlGetMatrix33on44`, `nlGetMatrix34`, `nlGetTranslate`,
`nlAddMatrix`, `nlSubMatrix`, `nlSetTranslate`, `nlTransposeMatrix`, `nlUnitRotation`, `nlLoadRechangeMatrix`, `nlReverse*`, `nlScale`, `nlScaleV`, the three loaders behind
`nlInvertMatrix` (read by hand, `functions.txt` has no entry for them), and `nlLoadMatrix`, whose second `FRCHG` is in the slot of the `RTS`.

**`unfilled-return`: a store of a float, or a move between registers, right before the only `RTS`, whose slot is empty.** When it optimizes, the compiler looks at the
instruction before the return. Only a use of PC or PR keeps such an instruction out of the slot, and inline assembly is never moved. Without optimization
(`-optimize=0`) the slots stay empty, but then every argument goes to the stack first. So the rule asks for a function that works through R4 to R6 and never touches R15.
Shown by it: `nlAddVector*`, `nlSubVector*`, `nlScaleVector`, `nlGetAverageVector`, `nlOuterProduct` (a `NOP` aligns its return, as after inline assembly), `nlGetMatrix`
and `nlGetMatrix8` (`MOV R4,R0`). Thirteen C forms of the vector functions, some with `volatile`, filled the slot in all those releases.

Checks: neither rule hits any of the 3,138 (Crazy Taxi 1) and 3,240 (Crazy Taxi 2) functions in our files of pure C. An earlier, wider form of the second rule hit one,
`GetCollision2DHeight`: it has several returns, and shared exits can leave a slot empty. So the rule asks for a single return that no branch jumps to.
Two functions of the memory card library in Crazy Taxi 2 (`vmsio_init`, `vmsfs_stat`) store or move before an empty slot too. That library is built with `-optimize=0`.
The second rule is the weaker one: it rests on how we read the compiler's source and on these counts, not on an instruction the compiler can't write.
In reshaped's Sonic Adventure 2, `njAddVector`, `njSubVector` and `njOuterProduct`, which do the same work in Sega's other library, are inline assembly too. Their code differs, so that
only supports it.

## Shown by the place of the constants: `nlLoadMatrix8` (40 bytes)

Its one constant stands in the middle of the function, behind a `BRA` that jumps just past it. In Kodachi's source (`decide_literal_pool_placement`, in
`src/shcasm/relax/literal_place.c` and `src/shcpep/pool/`) a pool goes there in three cases: in front of inline assembly, at a `switch`, or when code and constants since the
last return outgrow the reach of the loads (about 460 bytes with a word constant, 970 without). Here it's 12 bytes and there is no `switch`. A branch to
the next instruction in the C itself would be deleted. So inline assembly follows. The file is now written that way: the test for no address is C, the `FSCHG` part is
inline assembly without a size, and the compiler puts the constant in the right place by itself. `nlGetMatrix8` and `nlLoadMatrix` have the same pool.

A pool in the middle alone is no proof: 350 (Crazy Taxi 1) and 287 (Crazy Taxi 2) matched C functions have a `BRA` over constants. Count the bytes before it.

## Mixed files

Nine files hold C and assembly. They used to count with their whole range. Now their `ASM:` line names the open functions (`Open: NAME BYTES.`) and only those
bytes count. `nl_project_viewport`, `nl_matrix_multiply` and `nl_vec3_normal` have none left: their assembly functions break a rule and the rest is C.
`nlUnitMatrix` breaks `fschg-register-moves`.

In the README, the assembly with a shown origin is the sum of the files that `asmshare.py` prints (29,662 bytes), the head of `bootStart` (66), the 19 shown
files of `power_stone/` (924) and the shown functions of the mixed files (440), and the 910 bytes in
`power_stone/` that our own two rules show (their other 480 are in `own_asm/`, so in the first number).

## `nl_set_cull_range` (116 bytes), the last one in Crazy Taxi 1

Shown on 2027-01-01, by another decomp and by the place of its constants:

- FrescoFlacko's Power Stone has the same library routine at 0c0dce00 (`nl_objput_set_ofst_range`) in its
  [list of handwritten assembly](https://github.com/FrescoFlacko/power-stone/blob/cdc9f539e799fa80a51542d36d7d5b3245205e65/docs/matching/hand-written-asm.json).
  Its reasons: one address is loaded from two pool words, and the routine rewrites the pointer tables inside the code of `nlobjput_sub` and `nlobjput_sub_trnsl`,
  which are assembly. We had overlooked that entry, because their C file for this stretch leaves the routine out.
- Its constants stand before the last return. We compiled a C version with an empty function and another function behind it, in 5.0 R26, R28, R32 and 5.1 R1: all
  constants went behind the last function. The constants of the function in front of it are cut off early too, as they are in front of inline assembly.
  (The layout alone could also come from two file breaks in the original.)

Signs that we dropped, because C has them too: the last return, which nothing reaches (our C version in 5.0 R32 ends the same way), `BT` over `BRA; NOP` (35 cases in optimized
C that we match), and R0, R1, R2 taken from the lowest up (`remap_register_variables_to_scratch_registers` does that).

Nothing is open now.

The files that count as shown from before had no instruction check yet. Their proof is the note in each file.

## Tried as proof, and not good enough (2027-01-01)

- **An empty slot after the last `RTS`.** Of 763 returns in straight-line functions that we match as C, 176 have an empty slot, and in 10 an instruction stands in front
  that looks free to move (loads of `volatile` words, `ADD` to R15). So an empty slot alone is no proof. `unfilled-return` above also asks
  what stands in front of it and how the function takes its arguments.
- **A second `RTS` that nothing reaches** (`nlLoadMatrix`, `nlMultiMatrix`). Inline assembly with its own return gives it, but empty C functions behind a function look the same.
- **The builtins.** `_builtin_ld_ext` and `_builtin_st_ext` write the 16 moves of `nlLoadMatrix` and `nlGetMatrix` exactly, in r01 and r32. What differs is around them:
  with the pointer to the stack in a local, `nlGetMatrix` in C is exact up to the return value. The builtin then copies the pointer first
  whenever it is used afterwards (300 forms), and the game uses R4 itself. So its author knew that R4 is back at its start, which the compiler doesn't. `_builtin_ftrv`, `_builtin_add4`
  and `_builtin_mtrx4mul` give other code than the library's.
