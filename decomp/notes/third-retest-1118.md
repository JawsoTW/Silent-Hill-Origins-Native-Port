# Third decomp thread: re-test with the game's data loaded (2026-11-18)

The decomp-c test kit used to leave RAM outside the test window as zeros, so functions reading the game's constant
tables (floats, lookup tables, strings) were tested against 0. The kit's harness.cpp now loads the ELF's PT_LOAD
segments (code and data, .bss zeroed) into RAM before testing; cases still overwrite the window and their regions.
It also takes FROM=addr and SKIP=decimal,list, to resume long runs.

All 766 functions of batches 0400-0467 (kit decomp-c) were run again with it: 763 matched straight away. Fixed:

| Function | Batch | Problem | Fix |
|---|---|---|---|
| 0x1B24A0 PickTrack_1B24A0 | 0412 | a junk callee argument pointing into the stack hashed the prologue's register saves, which the hand-written code did not write | Frame + prologue saves |
| 0x1C5630 LoadSlots_1C5630 | 0415 | same | Frame + prologue saves |
| 0x1EC260 CloneNode_1EC260 | 0416 | test input only: random child pointers reached real data and recursed without end | the case now builds leaf children |

Batches 0412, 0415 and 0416 then passed run_kits.sh (ALL MATCH). Cloud only: not built on the PC or run in the game.
