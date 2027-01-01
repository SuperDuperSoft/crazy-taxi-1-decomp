# Credits

- **[SirGiggles2](https://github.com/SirGiggles2)** and **[SuperDuperSoft](https://github.com/SuperDuperSoft)** made this decomp, with a lot of help from AI agents (Claude and Codex).
  This repository starts with the finished version, so its history doesn't show who wrote what.

- **[consolesplayingconsoles](https://github.com/consolesplayingconsoles)** made
  [dc-decomp-kickoff](https://github.com/consolesplayingconsoles/dc-decomp-kickoff) and
  [crazy-taxi-decomp](https://github.com/consolesplayingconsoles/crazy-taxi-decomp). The build and compare tools and the generated C in
  `ct1-us/` come from there; we changed many of them. This project could not exist without that work. The author has not reviewed or
  endorsed this repo. If you are the author and want something changed or removed, open an issue and we will do it.
  Their terms are **credit, never profit**: if you use this work, say where it came from, link to both repositories above, and don't make money from it or from
  anything built on it.
- **[reshaped](https://github.com/reshaped)** and the contributors [dfchil](https://github.com/dfchil), [FlavioOSilvaDias](https://github.com/FlavioOSilvaDias) and
  [gyrovorbis](https://github.com/gyrovorbis) made the matching decomps of
  [Sonic Adventure](https://github.com/reshaped/sonic-adventure),
  [Sonic Adventure 2](https://github.com/reshaped/sonic-adventure-2) and
  [Jet Set Radio](https://github.com/reshaped/jet-set-radio). They also made [Kodachi](https://github.com/reshaped/kodachi), the rebuilt compiler, and [shckit](https://github.com/reshaped/shckit). They solved most of Sega's library code, and wrote down many
  compiler facts we use. **Their library C is copied here**: `sdk_sa1/`, `sdk_sa2/` and `sdk_jsr/` in `ct1-us/`, unchanged unless the
  `ORIGIN.md` beside it says so. All credit for it is theirs. Most of it has no open license, so ask reshaped before you reuse it.
  See each ORIGIN.md for adapted units.
  Their assembly files are in `src/jsr_asm/` and `src/sa2_asm/`.
  More of it is in `ct1-us/src/jsr_cut/`, with small changes listed there.
- **[gibletto](https://github.com/gibletto/mvc2-naomi-dc)** and the contributors [catallo](https://github.com/catallo), [HASJ](https://github.com/HASJ), [KClough](https://github.com/KClough),
  [TimeLincoln](https://github.com/TimeLincoln) and [matijaerceg](https://github.com/matijaerceg) decompiled Marvel vs. Capcom 2. Their work showed that parts
  of Sega's graphics library are assembly, where each file starts and what the routines are called. **Some of their files are
  copied here**, `nlintr.c`, `nlstrip.c` and the headers they need, with our changes, in `ct1-us/src/gibletto/`, and part of `nlxmtr.c` from their [Dead or Alive 2 decomp](https://github.com/gibletto/doa2-naomi). These stay under
  their license, the GNU AGPL-3.0. See the `LICENSE` and `ORIGIN.md` beside them.
- **[FrescoFlacko](https://github.com/FrescoFlacko)** made the matching decomps of
  [Power Stone](https://github.com/FrescoFlacko/power-stone), [Power Stone 2](https://github.com/FrescoFlacko/power-stone-2) and
  [SoulCalibur](https://github.com/FrescoFlacko/soulcalibur). **Library C from the first two is copied here**: `src/power_stone/` and
  `src/power_stone2/` in `ct1-us/`. All credit for it is theirs. The `ORIGIN.md` in each folder lists every piece.
  Their Power Stone builds on the [original Power Stone decomp](https://github.com/Subarasheese/powerstone-decomp) by **[Subarasheese](https://github.com/Subarasheese)**.
  The Power Stone code has no open license, so ask its authors before you reuse it.
  Power Stone 2 is under the MIT license, whose text is in `ct1-us/src/power_stone2/LICENSE`.
- **[decomp.me](https://decomp.me)** and **[decompals/wibo](https://github.com/decompals/wibo)**: the compiler archive and the
  program that runs it on Linux.
- **[Ghidra](https://github.com/NationalSecurityAgency/ghidra)**, for first drafts.

Crazy Taxi belongs to Sega. The work named above keeps its authors' rights; our [LICENSE](LICENSE) does not cover it.
