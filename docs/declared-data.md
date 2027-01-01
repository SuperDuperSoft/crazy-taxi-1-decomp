# Declared data

Tables, text and models stay on the player's disc ([rules](../CONTRIBUTING.md#rules)). `ct1-us/data.tsv` says which ranges those are and which code uses them. It holds addresses and our own notes, never the bytes.

| Crazy Taxi 1 | Bytes |
|---|---|
| Exact bytes from units | 616,652 |
| Declared data, from the disc | 789,712 |
| Declared fill, from a rule | 58,634 |
| Left: the ten boot functions, their constants and the filler between functions | 3,210 |
| **Whole file** | **1,468,208** |

## What the build does with it

`split_asm.py` cuts the file at the edges of each declared stretch, and marks those pieces as declared. Their words come from your `1ST_READ.BIN`. A fill is written from its rule. `exact_count.py` prints the declared bytes on a line of their own, after a `MATCH`, and never adds them to the exact count.

**Units win.** When a unit's code or `@data` covers a declared range, the unit's bytes count and the declaration does not. So adding a unit needs no change to `data.tsv`.

## How a range got in

`python3 -I tools/check/declared.py ct1 --write` finds 902 of the 914 rows:

1. Code loads the address of an object. An object runs to the next address that code or data names.
2. Every aligned word in a reached object that is an address in the file reaches another object, and so on.
3. Only stretches of 1 KB or more without code are traced. Rows that touch and lead back to the same function are one row.

`used_by` names one function that leads there, not all of them. `link` says whether its code loads the address (`direct`) or a table does (`table`).

The other 12 rows have a note. They were read by hand: most are data that nothing points at, such as unused debug menu records and library version text.

## How a range is checked

Without `--write` the same command compares every row with the disc and stops with an error when

- a byte of it decodes as code, a constant beside code, or is unknown,
- a function seems to end inside it (`lds.l @r15+,pr`, then `rts`),
- a fill holds any other value, or
- nothing leads to it and no note explains it.

Limits: the end of an object is the next address that something names, so unused data behind an object is counted with it. A short function that nothing calls, and that saves no return address, could still hide in a declared range.

## Not declared

6 bytes of filler: `0C0101EE-0C0101F0`, `0C010B9A-0C010B9C` and `0C011046-0C011048`. They stand in the pools of `bootMain`, `bootInstallVectors` and
`bootSelectDevice`, and come with them. Those three match only with [our modified Kodachi](boot-scheduler-rule.md), so the normal build keeps their original instructions.

The start code that used to stand here is source now: `0C010100` is a C function with an inline assembly head (`ct1_0c010100.c`), `0C020000` is reshaped's `strt1.src`.

Whether a place looks like code is a guess: `classify.py` takes its limit from samples of the matched code, so a new match can move it. Three rows
(`0C098FE0`, `0C1486A8`, `0C148780`) were read by hand for that reason. Their notes say what they hold, and a note wins over the look.
