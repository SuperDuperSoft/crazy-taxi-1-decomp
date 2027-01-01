# Contributing

All of the code matches, so what helps now is better names, clearer code, and the [missing compiler](README.md#wanted-the-missing-compiler).

## Rules

- **Only `MATCH` counts.** Every change must still build into the exact same bytes. Never change a tool, hash or test to accept a mismatch.
- **No game data.** No bytes, tables or text copied from the game, and no compiler files.
- **No disassembly**, with one exception: a part that was assembly in the original stays assembly. Its `ASM:` line says where it comes from and [how we know](docs/assembly-origin.md).
- **Keep the credit lines.** Code from other decomps stays in its own folder, with its `ORIGIN.md` and license. Code in `src/gibletto/` is under the GNU AGPL-3.0: don't paste it into other files.

## How a source file works

The first line says which part of the game the file builds, and with which options:

```c
/* @unit 0C0231B4-0C024710 -macsave=1 -extra=a=400 -round=zero +r01 */
```

The addresses are start and end in memory (file offset = address - 0x0C010000). `+r01` picks the compiler release. The build puts the compiled file in place of Sega's bytes at that address.
Parts that were assembly as a whole are `.src` files. See [assembly files](docs/assembly-files.md).

## Check a change

```bash
cd ct1-us
python3 tools/fcmp.py src/<file>.c <function> -v     # compare one function with the game
bash build.sh --sdk                                  # the whole game: MATCH or DIFFERS
cd ..
python3 tools/check/whatdiffers.py ct1-us            # after DIFFERS: which words are wrong
python3 tools/check/exact_count.py ct1-us            # after MATCH: the count, which must not drop
python3 -I -m unittest discover -s tools/check       # tests, no disc needed
```

`fcmp.py` is a guide, not proof: it can say `differs` for a function that is exact, when constants stand in the middle of its code. Only the full build decides.

The compilers pick registers by what came before in the file, so the order of functions and even an unused variable can matter.
