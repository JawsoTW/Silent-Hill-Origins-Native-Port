# PS2Recomp quirks, ranked

Written 2026-11-19 from `RECOMP_QUIRKS.md` (312 lines), `src/upper_fpu.h`, `base/patches/0001-cpu-math.patch` and
`NATIVE_RUNTIME_PLAN.md`. Planning only: no code was changed. Nothing here was tested in the game; the clean decomp
has not been built on the PC yet. Counts are rough (worked out from the addresses in the list).

The list has about 300 rows, but they fall into 12 kinds. Each kind is decided once, not row by row.
"Match PS2" means: once PS2Recomp is gone, change the code to do what the real PS2 does.
"Keep" means: leave the PC behaviour.

## Summary

| Rank | Kind | Functions (about) | What it touches in the game | Likely visible? | Suggestion |
|------|------|------------------|-----------------------------|-----------------|------------|
| 1 | VU0 microprograms run by the runtime | 10 functions, 40 call sites | collision, physics solver, RenderWare view culling | game-breaking if missing after the runtime swap | Keep now; write C versions before PS2Recomp goes |
| 2 | Float divide by zero gives Inf, and NaN/Inf compares | ~40 divides, ~330 functions with compares | trails, sprite/menu layout, capsule and box sweeps (collision), turning | yes, when a divide by 0 happens | Match PS2 |
| 3 | Float rounding (PC rounds to nearest, PS2 chops) | ~770 | almost all game math: physics, camera, player, AI, fades, fonts | rarely; small drifts | Match PS2 (cheap way), then compare |
| 4 | Integer divide by zero passes the game's `break 7` | ~45 | dust, bone frames, sound conversion, memory card format, movies, packets, physics solver | no on PS2 (it would crash) | Keep, but log it |
| 5 | 64-bit branches that test only 32 bits | ~60-120 | stream reading/writing, RPC, plugin counts, CD seek, row counts | no | Match PS2 (free) |
| 6 | `fixunsdfdi` / `FixunsSfDi` (2 functions) | 2 | float to unsigned 64-bit conversion | no (only numbers above 2^63) | Match PS2 |
| 7 | DMA wait loops (`bc0f`) never wait | 12 | GS packet driver, world step, movie start | no, while DMA is instant | Keep, unless the native DMA becomes async |
| 8 | VU reset bits ignored (ResetGraphicsPaths) | 1 | resetting VU0/VU1 | very unlikely | Match PS2 in the native runtime (clear VU0) |
| 9 | D-cache writeback/invalidate ignored | 3 | cache sync before DMA | no (the PC has no such cache) | Keep |
| 10 | COP0 Status bits masked | 1 | setup of the fade tables | no | Keep |
| 11 | `div.s` by 0 sets the DZ flag | a few dozen | nothing found reads the flag | no | Keep |
| 12 | ReturnLoweringSp: delay slot past the end | 1 | nothing calls it | no | Keep |

## 1. VU0 microprograms (rank 1)

Rows: 0x2C6138 FindBoxPairs, 0x2C5C88, 0x2C55C0, 0x2D12B0 QueryAtomsInBox, 0x2A4DB8 RunRowPrograms, and the 0938
group 0x2D4A70 ... 0x2D4F08 (ShapeBoxVU0).

- What it is: the game asks VU0 to run small programs (box overlap 0xDF0, 4x4 product 0xE68, and the solver's row
  programs). Today PS2Recomp's VU interpreter runs them. This is not a wrong result, it's a dependency.
- Effect if done wrong: collision and physics break (falling through floors, objects not touching), and the
  RenderWare view test could cull the wrong things.
- Suggestion: keep for now. Before PS2Recomp goes, write C versions of these programs and check them against the
  test kit's VU0 log (it already records every run with the registers). Running each program to the end at the
  `vcallms`, as now, is fine.

## 2. Float divide by zero and NaN/Inf compares (rank 2)

Rows with "x / 0 gives inf" or "a div.s by 0 included": 0x15AE10 UpdateTrail, 0x1C09B8 RebuildSpriteList,
0x1BCB70 / 0x1BCFD8 / 0x1C8720 (menus), 0x1BFBA0 DrawLinkArrows and the 0848 group, 0x2A84D0 SweepCapsule,
0x2A7428 SweepBox, 0x184038 HandleTurnMessage. Compares: every row that says "compares with IEEE rules".

- What it is: on the PS2 there is no Inf or NaN. x / 0 gives the largest float, and maths on it stays a normal
  number. On the PC, x / 0 is Inf, Inf * 0 is NaN, and a NaN fails every compare (`<`, `<=`, `==` are all false).
- Effect: only when a divide by zero really happens. Then the PC can do something the PS2 never did: a sweep test
  says "no hit" so the player passes through a wall, a trail or menu item jumps off screen or vanishes, a timer or
  clamp never ends. The two collision sweeps are the ones to worry about most.
- Suggestion: match PS2. Divides by 0 give the largest float with the right sign, compares treat exponent-255
  values as big numbers and tiny (denormal) values as 0. Most of this lives in a few shared helpers
  (`upper_fpu.h` and the runtime macros), so it's a small change. Base patch 0001 already does this for
  `min.s` / `max.s` and `cvt.w.s`.

## 3. Float rounding (rank 3)

Rows: most of the list (0x100000 ... 0x329F2C, every "rounds to the nearest float" / "through the FPU_* helpers").

- What it is: the PS2 chops float results (rounds toward zero); the PC rounds to nearest. A result can be off by
  the last bit.
- Effect: usually nothing you can see. Where it can show: long sums done every frame (timers, fades, camera
  blends) drifting a little, an exact `==` check after some maths coming out different, the physics solver
  settling objects in a slightly different spot, a font or menu edge landing one pixel over.
- Not game-breaking on its own.
- Suggestion: match PS2, the cheap way: the PC CPU can be told to round toward zero for the whole game (one
  setting at startup, plus in each game thread), instead of slow software helpers. That gets very close to the
  PS2, but not bit-exact in every case (the EE's multiply isn't fully IEEE). Then replay captures and compare. If
  nothing changes, either choice is fine. This is open question 1 in NATIVE_RUNTIME_PLAN.md, which leans the other
  way (plain PC floats); I'd try the rounding switch first since it costs nothing.
- VU0 vector maths (0x2977F0 and the "VU0 products" rows) are the same kind and go with this decision.

## 4. Integer divide by zero and `break 7` (rank 4)

Rows: 0x1BDA20 SpawnDust, 0x1BD860 UpdateDust, 0x1E9768 GetBoneFrame, 0x20F4B8, 0x20F668, 0x21FB78 and the other
0816-0826 rows, 0x2C2198 SplitBlocks, 0x2B4B68 RunSolverRows, 0x2638B8 / 0x263FC0 / 0x24C638, 0x2E7150 / 0x2E6360 /
0x2E7820 / 0x2E50D0 (sound conversion), 0x2F2F58 FormatMemoryCard, 0x2FE6A0 SetupMacroblock, 0x2F68A0, 0x181130,
0x157820, and the libgcc 64-bit divide helpers 0x328AE0 / 0x329360 / 0x3299C8 / 0x1F6C28.

- What it is: the game checks for a divide by 0 and runs `break 7`. On a real PS2 that trap stops the game. In
  PS2Recomp the break does nothing and the game carries on with a junk result.
- Effect: if any of these ever fired on a real PS2 the game would freeze or crash. So in normal play they don't
  fire, and keeping going is better than crashing.
- Suggestion: keep, and add a one-time log line ("divide by zero at 0xNNNNNN") so we'd find out if one ever fires on
  the PC. The few divisions without a check (0x21FCA8, 0x207D58, 0x2638B8 and others) give an undefined result on
  the PS2 too, so keep those.

## 5. 64-bit branches that test only 32 bits (rank 5)

Rows: 0x2A3AD8 ReadAndAdvance, 0x2A36D0 StreamWrite, the eighth thread's RPC/stream rows (0x2F0D28 ...), 0x274118
CdStreamSeek, 0x15CDE8 / 0x165290 (plugin counts), 0x1DDBE8, 0x1DB878, 0x17F878, 0x181978, 0x20E608 and the other
0817-0828 rows, 0x1DE4D8, 0x1BFBA0.

- What it is: a `bltz` / `blez` / `bgez` / `bgtz` on a 64-bit register; PS2Recomp looks at the low half only.
- Effect: none in practice. Every value here is a normal 32-bit number, so both give the same answer (stream
  positions would need to pass 2 GB).
- Suggestion: match PS2. In native C this is just "use the right type", with no risk.

## 6. fixunsdfdi / FixunsSfDi (rank 6)

Rows: 0x329270, 0x1F69B0.

- What it is: converting a float to an unsigned 64-bit number. For values of 2^63 and up, PS2Recomp skips the
  halving step, so the answer is wrong.
- Effect: none seen; the game would need a number that large.
- Suggestion: match PS2 (the normal library behaviour).

## 7. DMA wait loops that don't wait (rank 7)

Rows: 0x2B2B68 UpdateWorldStep, the GS driver group 0x22F680 / 0x22F4F8 / 0x22FD98 / 0x22E3E0 / 0x22F778 /
0x22FA28 / 0x22E120 / 0x22EF58 / 0x22E958, 0x22DCE8 FlushPacketBuffer, 0x182568 StartMovie.

- What it is: on the PS2 these spin until a DMA transfer is done. In PS2Recomp the DMA has already finished, so
  skipping the wait is correct.
- Effect: none today.
- Suggestion: keep, as long as the native runtime also finishes DMA right away. If DMA or drawing is ever moved to
  another thread, these become real waits.

## 8-12. Small ones

- **8. ResetGraphicsPaths 0x24F928**: the write that should reset VU0 and VU1 does nothing. Once drawing is on librw,
  VU1 is gone. Suggestion: in the native runtime, clear VU0's state there (trivial). Unlikely to be visible.
- **9. D-cache sync 0x321AE8 / 0x321C18 / 0x3242E0**: the PC has no PS2 data cache to flush. Keep.
- **10. COP0 Status mask 0x238718**: only setup bits. Keep.
- **11. DZ flag on `div.s` by 0**: nothing found reads the FPU flags. Keep (goes away with the CPU model).
- **12. ReturnLoweringSp 0x32438C**: the PS2 would lower sp by 0x40 here, but nothing calls this function. Keep.

## Rows to tidy in RECOMP_QUIRKS.md

These aren't real differences or are broken rows:

- 0x1C0160 StepTabMenu: says "same on the EE". Not a quirk.
- 0x1C1750: row 298 says the row above it is a mistake (already done as DuplicateHalves4).
- The row starting "7 (no rows) | 0x2B4B68_RunSolverRows" is broken (lost its first columns). It's a `break 7` in
  RunSolverRows and belongs to rank 4.
- 0x182568 StartMovie and 0x15C300 / 0x157820: their `cvt.w.s` part already does what the PS2 does (base patch
  0001 truncates and saturates). Only their other float maths is a quirk.
- 0x2A84D0, 0x2A7428, 0x1C1750: the branch part says "no difference here".

## Suggested order

1. Build and play the clean decomp, as planned. While doing it, a log line for rank 2 (float x / 0) and rank 4
   (integer divide by 0) would show which of these ever happen in real play.
2. Rank 2 (float divide by zero and compares): small, and the one most likely to fix something you can see.
3. Rank 3 (rounding): flip the rounding mode, replay captures, compare.
4. Ranks 5 and 6: do them during the "de-guest" pass, they come for free.
5. Rank 1: write the VU0 programs in C before PS2Recomp is removed (step G in NATIVE_RUNTIME_PLAN.md).
6. Ranks 4, 7-12: keep; check rank 7 again if the native DMA design changes.
