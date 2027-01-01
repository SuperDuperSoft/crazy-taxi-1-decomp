# Assembly files of the original

Some of Sega's library files were assembly, not C. Here they are `src/**/*.src`, built by `asmsh` as they are.

## How we know a file was assembly

On 2026-12-23 every `.src` file of these decomps was assembled and searched for in the game, with the relocated words left out:
Sonic Adventure, Sonic Adventure 2, Jet Set Radio, Power Stone 1 and 2, Soulcalibur, San Francisco Rush 2049, Marvel vs. Capcom 2 (three
repos), Capcom vs. SNK 1 and 2, The Typing of the Dead, Despiria, Seaman, Resident Evil Code: Veronica and an Atomiswave BIOS. About a
dozen of the files did not assemble on their own and were not searched.

| Source | What it gave |
| --- | --- |
| reshaped's Jet Set Radio and Sonic Adventure 2 | 12 whole files: runtime helpers, the GD-ROM calls, the interrupt stubs, the VMU screen copies |
| Marvel vs. Capcom 2 (gibletto) | the map of `libnlobj`, Sega's model drawing code: 7 files, and the sine helpers of `nlmatha` |

The `libnlobj` code is not copied from that repo. It comes from our own listing (`tools/check/asmunit.py`). The repo gave the file
borders and part of the names; the `nl_objasm_*` names come from
https://github.com/consolesplayingconsoles/crazy-taxi-decomp.

## Left as original bytes

* `nlAtan256` (`0C089460`) uses a 132 byte arctangent table. Tables from the game stay out of this repository, so the file holds the code only and the table comes from your disc.
* `nlobjbmp` (`0C086100-0C086B70`) has a 16 byte lookup table in it three times. The code is cut around the tables: a piece ends at a label where the table starts.

## Facts about the tools

* The linker groups sections by alignment, so a file with `ALIGN=4` or `32` went to the end of the program. `align_section` in the link
  command file keeps the input order.
* Gaps from `.ALIGN` and `.RES` hold `EE`. `asmsh` itself fills `.ALIGN` in code with `NOP`. Write
  `.DATAB.B n,H'EE`.
* `asmsh` refuses long comment lines. Keep them under 100 columns.
