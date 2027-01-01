<p align="center">
  <img src="docs/images/banner.svg" width="960" alt="Crazy Taxi 1, rebuilding the game's source code byte for byte. 100% of the code matched, 99.6% with original compilers.">
</p>

# Crazy Taxi 1 matching decomp

**All of Crazy Taxi 1's code is matched.** Every function in the US Dreamcast version now has source code that turns back into the exact same bytes as the game on the disc.

> [!NOTE]
> **There is no game in here.** You need your own US disc of the game. This is a fan project, not connected to Sega.

## What is this?

A game disc holds only machine code: numbers for the console, not for people. Sega's source code was never released.
A **decompilation** works backwards and writes source code that people can read and change.

A **matching** decompilation has a strict test. We run our source code through the tools that game makers used at the time. The result must equal the original game, byte for byte.
If one byte is off, that piece doesn't count.

Most of the game was written in C. Small parts, mostly math, were most likely written in assembly, so they stay assembly here.

## Where we are

| Code, 2027-01-01 | Matched | With original compilers | Functions left |
|---|---|---|---|
| **Crazy Taxi 1** | **100%** | 99.6% | 0 |

These numbers are about **code**. Most of the data (models, tables, text) still comes from your own disc when you build.

<details>
<summary>The exact numbers</summary>

| | Code | From C | Assembly, origin shown | Not matched |
|---|---|---|---|---|
| Crazy Taxi 1 | 609,264 bytes | 94.7% | 5.3% | 0% |

- **Assembly, origin shown:** we can show that [the original was assembly too](docs/assembly-origin.md).
- **The 100%** includes ten boot functions: 2,372 bytes with their constants, 0.4% of the code. The next section explains them. The normal build keeps their original instructions, and `exact_count.py` leaves them out of its count.
- **The rest of the file** is tables and text, plus padding. All 799,698 bytes of tables and text are accounted for: 9,760 are in our source and the build [takes the others from your disc](docs/declared-data.md).
- The [code total](docs/classification.md) is an estimate. It moves a little as unknown bytes get sorted.

</details>

## Wanted: the missing compiler

> [!IMPORTANT]
> **We are looking for Hitachi SHC 5.0 release 29 or release 30** (`5.0r29` or `5.0r30`).
> It could take Crazy Taxi 1 from 99.6% to a **true 100%** with an original compiler.

A compiler turns source code into machine code, and each release does it a little differently. Ten small functions that start up the console match none of the releases we have:

| Hitachi SHC release | Do we have it? | Does it build the ten boot functions? |
|---|---|---|
| 5.0r28 | Yes | Not all of them |
| **5.0r29 or 5.0r30** | **No** | **Our best guess** |
| 5.0r31 and later | Yes | Not all of them |

For now we build those ten with [Kodachi](https://github.com/reshaped/kodachi), a modern rebuild of the compiler, after changing one of its rules. With that change, the whole game comes out byte for byte.

The release number is a **guess, not proof**. The boot code behaves partly like 5.0r28 and partly like 5.0r31, which points to a release in between. [How we worked that out](docs/boot-scheduler-rule.md)

**Do you have it?** Please [open an issue](https://github.com/SuperDuperSoft/crazy-taxi-1-decomp/issues/new) and tell us which version you have. Don't post the compiler files in this repository.

## Build it

You need Linux (x86_64) or WSL on Windows, Python 3, `curl` and your own disc.

```bash
bash start.sh /path/to/1ST_READ.BIN
```

You can also pass the `.gdi` file of your disc. The script checks your file, downloads the Hitachi compiler from the public decomp.me archive, and builds. It must end with `MATCH`.

To build again later, run `bash build.sh` in `ct1-us/`. With a Kodachi checkout in `~/kodachi`, at a [commit we checked](tools/kodachi/revisions.txt), the build uses that first. `bash build.sh --sdk` uses only the original compilers.

The normal build keeps the original instructions of the ten boot functions. To build those from C too, follow [these steps](docs/boot-scheduler-rule.md#do-it-again).

## Find your way around

| Where | What |
|---|---|
| [`ct1-us/src/`](ct1-us/src) | The game's source code. Each file's first line says which part of the game it builds |
| [`ct1-us/sdk_sa1/`](ct1-us/sdk_sa1), [`sdk_sa2/`](ct1-us/sdk_sa2), [`sdk_jsr/`](ct1-us/sdk_jsr) | Sega's library code, from reshaped's decomps |
| [`ct1-us/boot/`](ct1-us/boot) | The boot functions that need the modified compiler |
| [`docs/`](docs) | How we know what we claim here |
| [`tools/`](tools) | Tools for building, counting and checking |

Want to change something? Read [CONTRIBUTING.md](CONTRIBUTING.md) first.

## Credits and license

This builds on the work of many others. Much of the library code was solved by reshaped's
[Sonic Adventure](https://github.com/reshaped/sonic-adventure), [Sonic Adventure 2](https://github.com/reshaped/sonic-adventure-2) and
[Jet Set Radio](https://github.com/reshaped/jet-set-radio) decomps and is used here with credit. The build tools and many first drafts come from
[consolesplayingconsoles](https://github.com/consolesplayingconsoles/crazy-taxi-decomp), who asks for **credit, never profit**: don't make money from their work.
Thanks to everyone in [CREDITS.md](CREDITS.md).

The parts we made are under the MIT license; [LICENSE](LICENSE) says which. The files in `src/gibletto/` are under the GNU AGPL-3.0. Crazy Taxi belongs to Sega.
