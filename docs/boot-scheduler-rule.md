# The boot code follows a scheduler rule that no compiler we have uses

Crazy Taxi 1, US, 0C010170-0C011B7C. Result of 2027-01-01.

**All ten open boot functions (1,904 bytes, 2,372 with their constants) build from C, and the whole game links byte for byte. But the compiler is Kodachi with a rule that WE changed.**
It is no release by Hitachi or Sega, and no original compiler in our collection gives these bytes. We count them, and the README names them apart. The normal build keeps their original instructions (`+asmfunc`), and `exact_count.py` doesn't count them.

## The question

The same file needs 5.1r01 (or 5.0r31) for most functions and 5.0r28 for a few others. The difference is one thing: whether the load of a
constant from the literal pool may move in front of a store.

| Compiler | Load of a constant in front of an ordinary store | in front of a register save (`mov.l r14,@-r15`) | in front of `sts.l pr,@-r15` |
|---|---|---|---|
| 5.0r28 | no | no | |
| 5.0r31, 5.1r01 | yes | yes | yes |
| the boot code | yes | **no** | yes |

## The rule

In Kodachi the decision is in `src/shcasm/sched/superscalar_alias.c`, `add_superscalar_mem_store_deps`. Three changes to the r31 rule give the boot code:

1. An instruction is a store when its group is a store group. r31 also asks its operands, which makes `sts.l pr,@-r15` a store.
2. The early way out for constant loads, before any store is looked at, is gone.
3. The other instruction is judged by its group too, not by its operands.

The later test for constant loads stays. It needs the address expression of the store, and a push has none, so a push holds the load back.
`ct1-us/boot/boot_rule.py rule <kodachi checkout>` makes the changes in a Kodachi checkout at the accepted commit.

## What could have disproved it

One rule must fit every function of the five files, so a function that was exact before and is not any more would end it. The first version (without
change 1) broke bootDevInit, bootDevCommand, bootDevCheckStatus and bootSerialReady. With all three, none gets worse.

| Compiler (sources unchanged) | functions at score 0 of 53 scored |
|---|---|
| r01, r31 | 37 |
| r28 | 30 |
| r31 or r01 with the rule | 43 |
| r28 with the rule | 32 |

So everything but this rule is like r31, and bootInitBuffers is nearer with r31 than with r01. That points to a release between 5.0r28 and 5.0r31. It is no proof of one.
What would still disprove it: an original compiler of that time that gives other code for these files.

## The result

With that compiler for the boot files and the original SDK for everything else, the whole game links byte for byte (sha256 `67daaabc...c044`) with these ten in C:
bootMain, bootRunPacket, bootTimerTick, bootInstallVectors, bootSelectDevice, bootDevRecv, bootDevSend, bootSerialInit, bootSerialGetByte, bootInitBuffers (1,904 bytes).

The changes of the C that were needed beside the rule:

| Function | Change |
|---|---|
| bootMain | `r = 3` before the zeros; D_ac00f714 is not volatile and is set before the pointer |
| bootRunPacket | `r` is declared before `p` |
| bootInstallVectors | a full prototype for the copy; the template's start by its own name |
| bootSelectDevice | the second case sets its pointers in the order of the first (found by the link: 2 bytes) |
| bootSerialInit | the port's registers are not volatile; an empty statement behind the first `break` (a macro that ends in `;`) |
| bootInitBuffers | see below |
| the other four | none |

## bootInitBuffers

It is the last function of 0C010100's file, not a file of its own: the same flags, bootCopyWords right in front of it, assembly right behind it. The match needs
bootCopyWords in the same file. `boot_rule.py link` appends it there; `ct1-us/src` keeps the old border until an original compiler confirms it.
The C is `ct1-us/boot/ct1_0c010c18.c`. What it took:

- A struct round the real array (`struct { int w[8][128]; }`). Every access stays inside the array.
- SPC at offset 120 is stored through R0. SHCGEN (`select/operator.c`) asks for R0 when the sum is right under the `*`. A variable in a register is fine there.
  A cast between the `*` and the sum prevents it, so it has to be `((int *)((int)&T.w[0][30]))[i * 128]`, not `*(int *)((int)&T.w[0][30] + i * 512)`.
- All offsets of the loop count in words (`i * 128`), or the loop gets two counters.
- r2 and r3 in the third loop depend on the choice before it, in the copy loop: both of its arguments are written from `(int *)&T`.

These casts give the bytes. They are no proof of how Sega wrote it.

## Do it again

You need `gcc` and `make`. In a throwaway clone that says `MATCH` with `bash build.sh --sdk`:

```bash
python3 ct1-us/boot/boot_rule.py rule ~/kodachi-copy       # a checkout at the commit in tools/kodachi/revisions.txt
make -C ~/kodachi-copy RELEASE=r31                             # then find the folder with its shc
python3 ct1-us/boot/boot_rule.py link <that folder>        # needs wibo on PATH; must say MATCH
```
