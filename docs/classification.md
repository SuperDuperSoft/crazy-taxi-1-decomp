# What the bytes outside our source are

`python3 -I tools/check/classify.py` sorts every byte that no source unit covers. It needs your `1ST_READ.BIN` in `ct1-us/`, no build, and under a minute. With `--write` it saves the lists in `build/classify/`: addresses, sizes and reasons only, never game bytes.

| What no unit covers | Bytes |
|---|---|
| Code of the ten boot functions, and their constants | 2,386 |
| Unknown to the tool, all declared as data | 4,440 |
| Tables and other data | 760,575 |
| Strings | 24,923 |
| Padding | 59,232 |
| **In total** | **851,556** |

The original compilers build 606,892 of 609,264 bytes of code (99.6%). The other 2,372 are the ten boot functions with their constants, which match with [our modified Kodachi](boot-scheduler-rule.md).
The 14 bytes between 2,386 and 2,372 are filler.

`classify.py` itself prints 606,892 of 613,718 (98.9%), because it counts unknown bytes as code. Its 4,440 unknown bytes look like code to its guess, but all of them are in reviewed rows of `ct1-us/data.tsv`, so they are data. See [declared data](declared-data.md).

## How sure it is

- **Evidence.** Code is what control flow reaches from a known function. Constants beside code are what that code loads. For data, `high` means code loads the object's address and the byte is within 4 KB of it. `medium` means farther in, or reached only through another data word.
- **Check for hidden code.** In each 256-byte window the tool tries to run from every address. Matched code windows pass at a limit set to miss 1% of them. None of the 27 windows in matched data tables passed, which is a small sample.
- **Limits.** A function shorter than about 90 bytes could hide inside a data block if nothing points at it. Control: 3,402 of 3,439 catalogued starts inside matched units decode cleanly.
- **New functions marked `low`** are only shaped like code. Entries a few bytes apart can be one function.
