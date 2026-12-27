# PS2 size limits in the native pieces (port 12100)

Rule (12-24): when a native piece replaces a PS2 one, no PS2 size limit stays in it by accident. Each one is
either removed or kept on purpose, and every kept one is listed here with the reason. New patches are checked
automatically: `port-check/ps2_limits_scan.py` (run by `check_patch.py`) flags any new line with a PS2 size
(32 MB main RAM, 0x1F00000 heap cap, 2 MB IOP / sound RAM, 4 MB GS memory, 16 KB scratchpad) unless that line or
the one above says `PS2-LIMIT-KEPT: <reason>`. A kept limit also gets a line below.

Why: the PSP-mode DARK STREETS freeze (11400-11405). 9713 moved the game heap into the PC memory window but kept the
PS2's ~23.5 MB. The heap filled up and a model copy came back empty. Nobody had written that limit down.

## Removed

| Limit | Where | Removed by |
|---|---|---|
| Game heap held to the PS2's ~23.5 MB | System.cpp SetupHeap / EndOfHeap (9713) | 11405: grows through the window, 1 MB at a time |
| Runtime's own heap (kernel-made thread stacks, SIF / GS / font packets, movie callback data, IOP-side allocations) = 512 KB + the gap to the main stack | ps2_runtime.cpp setupGuestHeapFromGuest | 12100: also gets the game heap's old PS2 RAM range (~23.5 MB, empty since 9713) |
| memcpy / memset / string copies cut at 32 MB | LibC.cpp sanitizeMemTransferSize | 12100: the window's part in use |
| Disc reads with another register layout tried only up to 32 MB | CD.cpp | 12100 |
| SIF call sizes judged at 32 MB | RPC.cpp looksLikeSize | 12100 |
| Guest addresses wrapped at 32 MB in the stack guard, store watch, PS2X_WATCH_ADDR, 4852 / 9509 sound logs, frame call-chain reader (a heap address landed on the main stack: false `[stack-guard]` lines once the heap passes 31 MB) | ps2_guest_core.h, ps2_runtime.cpp, ps2x_snd_glue_9500.cpp | 12100: the window rule (ps2xRamOff9711) |
| Sound RAM 2 MB | game's sound RAM pools 0x6B4290 / 0x6B42B0 | earlier port (PS2X_SOUND_RAM_MB, default 8) |

## Kept on purpose

| Limit | Why it stays |
|---|---|
| Main RAM's low 32 MB (code, the game's static data, the main stack at its top) | The game's code and data sit at fixed PS2 addresses there. It isn't a size the game runs out of: the heap moved out (9713, 11405). |
| Addresses above the window's part in use wrap at 32 MB (ps2xRamOff9711) | Same as the PS2's RAM mirrors, so a stray game pointer acts as it did on the PS2 instead of reading unopened memory. |
| Memory window 256 MB (game heap up to ~224 MB) | Guest addresses 0x10000000 up are hardware registers (I/O, VU, GS) and the game's pointers are 32-bit. That is about 10x what the game ever uses. |
| GetMemorySize answers 32 MB | The kernel's answer about EE RAM. The game calls it only through DispatchByMode; the heap's size comes from SetupHeap / EndOfHeap. |
| Scratchpad 16 KB | The game uses fixed addresses 0x70000000-0x70003FFF as fast RAM. |
| VU0 4 KB / VU1 16 KB | The game's and RenderWare's VU programs and data are laid out for those sizes. |
| GS memory 4 MB | The game's RenderWare texture cache places pictures by GS address. Our renderer draws from the pictures in RAM, and GS memory is idle after start (9706). |
| IOP RAM 2 MB; IOP-to-sound copies up to 2 MB (9500), IOP RPC transfers up to 2 MB | The copy source is IOP RAM itself. Nothing native fills it (0 of 2 MB used in game, 9700 run). |
| Sound chip RAM 8 MB | Already 4x the PS2's. The chip's address registers reach 8 MB. |
| 48 sound voices, 8 music streams, 16 KB music ring per channel | These are the game's own sound tables (RWA voice table 0x680 bytes, stream request block 0x70E680). More voices would change the mix: sounds the PS2 cut off would play. |
| SIF RPC packet / server / TLS pools (64 KB rings at 0x01F00000) | Reused in turn, so they can't run out. Mostly idle now that sound, disc and saves are native. |
| Disc handles 64 | More than the game ever opens. |
| Memory card "free space" 7900 KB | Always shown as free, and saves are files (N.sav), so the number of saves isn't limited. |
| Code region check: 32 MB | The ELF's code is in PS2 RAM. |
| Texture sanity check up to 4 MB in 4868's picture check | Only a sanity bound on reading a game raster (the largest PS2 picture is 1024x1024x32-bit = 4 MB). |
| Debug replay DLL saves 32 MB of RAM | Debug only (F9 captures aren't used). |
| The game's own pools (small-block pool, slot tables, item and actor counts) | That's game logic, not a native piece. Their memory comes from the heap, which has room now. If one runs out it gets its own fix under Bug Fixes. |
| Scratchpad 16 KB (port 12415) | The game no longer uses the PS2 scratchpad (12408, 12409, 12413). The 16 KB is only made if something we missed still reaches a scratchpad address, and then it must act like the PS2 chip it stands for. |
