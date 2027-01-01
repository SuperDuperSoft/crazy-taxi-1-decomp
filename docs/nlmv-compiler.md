# nlmv.c: which compiler built the CT1 3D library, and what its file still needs (2026-12-24)

`ct1-us/src/nlmv.c` and `ct1-us/src/nlmv_shadow.c` are one file of the NAOMI library in the US game: the shadow volumes, `0C07B5A0-0C07C690`.

## The compiler

SHC **5.0 release 28** with `-align16 -round=zero -extra=a=400`. Release 26 gives the same code for this file. 5.0r32 and every 5.1 release
are worse for `nlmv.c` (`nlmv_shadow.c` compiles the same with many releases, so it proves nothing), and 5.0r10 refuses `-fpu=`. A unit asks for it with `+r28`; the build then needs `SDK_R28_PATH` in `.env`.

## Source forms that decided a register

| C | effect |
|---|---|
| `while (1) { ...; if (more == 0) { break; } }` instead of `do ... while (more)` | the loads take r2, r2, r3 instead of r3, r3, r2 (`nlMvChgObjPutPolAttr`, 9 to 0) |
| a pointer to words read with a cast, `(Uint32 *)nl_list[1]`, instead of a struct field of the pointed type | the list address and its value stay in two temporary registers (`nlMvSendTriangle`, 13 to 6) |
| passing `(float *)&m` of a struct instead of `m.m` | the stack address is made again at each use, no r14 (`nlMvLoadFlatMatrix`, 8 to 0) |
| `for (;;)` with `return 0` inside instead of `while (x >= 0)` | the test stays at the top of the loop (`nlMvChgIndexPolAttr`, 26 to 0) |
| a local pointer to a global struct, `VEC3 *shift = &mv_shift;` | the address keeps one register (`nlMvCalcEdgeA`, `nlMvCalcEdgeB`, `nlMvObjPutSub`) |
| `for (i = 0; i < count; i++, a++, b++)` and `vertex++; cut++;` in the body | the order of the additions at the end of the loop (both edge functions) |
| an assignment inside the condition, `if ((last ^ (w = mv_near[b].w.i)) < 0)` | the two variables overlap, so they get different registers (`nlMvPutStrip`, 166 to 0) |
| the loops written in the function, not as `#pragma inline` helpers | an inline function's arguments are evaluated first, which moves loads (`nlMvPutModel`, 13 to 0) |
| the global pointers `mv_side_cut`, `mv_far_cut`, `mv_near_cut` used directly, no locals | the first loads and their order (`nlMvPutFaceClip`) |
| two names for two words of one struct (`mv_first_param`, `mv_first_param1`) | each word has its own address constant (`nlMvSendTriangle`) |

## The last function, nlMvPutPolygon (2027-01-01)

Every function of this file is C now. Three things were needed together:

- The two ends of the edge are read through a `Sint16 *` made before the loads.
- `if (0U) { if (k) { k++; } }` stands between that pointer and the loads. An empty block there starts the temporary registers again, and the dead test
  inside takes one of them, so the first load gets r2. `if (0U) { k++; }` alone starts them again but gives r3.
- An empty `do { } while (0);` at the end of the outer loop and a dead `mv_near[b].x++` at the end of the function swap the stack places of
  `k * 16` and `a * 16`. Neither works alone.

The last six functions are a file of their own for now. Where the compiler puts constants depends on the length of the functions before them.

## The build tool

`fill.py`: with `-align16`, a pool that ended on a 16-byte boundary has no `.ALIGN` behind it. When `+asmfunc` removes that pool, the function
behind it gets its padding back (`gap16`).

## An extern declared as one type and read as another (2026-12-31)

Four functions of this library were "the right instructions in another order". In each, a global is declared as one type and read through a cast to
another, without `volatile`:

| Function | Declaration | Use |
|---|---|---|
| `put_volume` | a struct of three words | `((Uint32 *)&nl_mv_param)[0]` |
| `nldispstripSub`, `nldispstripTexSub`, `nldispstripTexOfsSub` | `extern Uint32 nl_vertex_buffer;` | `( *(NLVERTEXBUF *)&nl_vertex_buffer ).slot` |

SHC then does not share the loads, as with `volatile`, but still moves the instructions around them. If a `volatile` view gives the right instructions in
another order, try this next.
