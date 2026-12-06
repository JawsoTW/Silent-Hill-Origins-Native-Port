# Code on the Silent Hill: Origins disc (SLUS_217.31)

Made 2026-11-17 from the copy of the main ELF and the SH.ARC list/extract in the project files (sho_cloud_pack,
2026-11-04) and the game log from that pack. Updated 2026-11-18 from a read-only scan of the real disc on the
laptop (/run/media/you/SILENT_HILL_ORIGINS): file list, IRX sizes, and every SH.ARC / IGC.ARC entry checked.

## Short answer

The decomp's scope is **one EE program**: SLUS_217.31. There are no EE overlays or code loaded from archive
files. Everything else that is code is either Sony/middleware IOP modules (run by PS2Recomp's IOP emulator, not
translated) or VU microcode that sits *inside* the main ELF.

## 1. The main program: SLUS_217.31

| | |
|---|---|
| File size | 6,046,756 bytes |
| .text (EE code) | 0x100000-0x329F34, 2,269,108 bytes |
| Functions | 9,652 (tools\recomp\sho_functions.csv, 2,249,780 bytes in functions) |
| Entry | 0x1F61E0 (_start) |
| PS2Recomp | **translated** (static recompile to C++) |

It includes the game, RenderWare, and Sony libraries linked in (libkernl, libsif, libpad, libmc2, libsd/libsdr
EE side, libmpeg, libvu0, etc.). Of note:

- **libmpeg** (Sony MPEG decoder for the FMVs) lives at about 0x2F8F00-0x303000 (~116 functions, ~41 KB).
- **Correction for note 0506:** the "loaded module's handlers with the module's own gp" (0x2F99A8 CallModuleHandler,
  0x2F9A20 CallModuleStart) are libmpeg's **callback table**, not a loaded module. sceMpeg stores each callback as
  {function, data, gp} at mp->+0x40 (+0xC + n*12), and calls it with the caller's saved gp. Every caller is inside
  libmpeg itself (0x2FA914-0x302914), and the strings around it are libmpeg's ("_sceMpegSliceA0(): error happens",
  "Invalid macroblock_type code"...). The callbacks point back into the main ELF. No separate code file.
- **Kernel patches inside .data.** libkernl copies three small blocks of R5900 kernel-mode code into kernel memory
  at start-up (0x327240 / 0x3273F0 / 0x328650: 0x7A8 bytes from 0x687620 to 0x80074000, 0x28 bytes from 0x688528
  to 0x82000, 0x330 bytes from 0x6885B8 to 0x80075000). Stock Sony code. PS2Recomp HLEs the kernel, so these are
  never run; the decomp can treat them as data.
- No other ELF or IRX is embedded in the file (no second `\x7fELF`, no `.iopmod`).

## 2. How the game loads other code

All found by following the strings and calls in the ELF:

- **IOP reboot:** 0x1F5C30 builds `cdrom0:\Modules\IOPRP300.IMG` and calls sceSifRebootIop (0x326D80, uses
  `rom0:UDNL `), then waits on sceSifSyncIop (0x326D30).
- **IRX loads:** 0x1F5688-0x1F5B64 load nine modules by path from `cdrom0:\Modules\` with sceSifLoadModule; the
  memory-card code (0x1D5BB4) loads `mc2_d.irx` later. No sceSifLoadModuleBuffer (load from memory) was found.
- **No EE code loading:** the LoadExecPS2 and ExecPS2 syscall stubs (0x320F60 / 0x320F70) have no callers. Of the 23
  FlushCache calls, 20 pass 0 (write back data cache for DMA). The only three that flush the instruction cache
  (FlushCache(2), which a code loader would need) come right after libkernl's three kernel-patch copies
  (0x327280, 0x327428, 0x328698), so nothing else loads code. The string `cdrom0:\SLUS_000.00` has no code reference found.
- SH.ARC and IGC.ARC are data only (checked on the real disc, every entry unpacked). Archive format "A2.0":
  header {magic, count, data start, name table offset, name table size}, then 16-byte entries from 0x14
  {name offset, data offset, packed size, unpacked size}; unpacked size 0 = stored, else zlib.
  - SH.arc: 491,152,188 bytes, 1,486 entries, 811 MB unpacked (657 .txd, 265 .jpg, 40 .xml, 16 .cmi, rooms/streams,
    object/character/item defs, Inventory.arc (nested A2.0, 173 entries), Strings.Eng/Fre/Ger/Ita/Jap/Spa,
    MC_Icon.ico, pad.stream, a stray Thumbs.db). Most `jr ra` words in any entry: 1. No ELF/IRX anywhere.
  - IGC.arc: 248,949,585 bytes, 35 stored .IGCStream cutscenes (IGC_2_Chase ... IGC_30_Town, ButcherDeath,
    FlaurosDeath, Hole, NurseDeath). 0 `jr ra`, no ELF.

## 3. IOP modules (IRX) on the disc

All are run by **ps2xIOP**, PS2Recomp's IOP emulator: the real IRX is loaded into emulated IOP RAM and its
R3000 code is **interpreted** (log: `[SIF module] load-emulated`, `[IOP] loaded IRX`). The IOP kernel the modules
call into (sysmem, loadcore, thread, SIF, etc.) is HLE in C++; the SIO2 and SPU2 hardware are emulated
(patches 0030, 0058). None of these are translated or decompiled.

Sizes are the real file sizes on the disc. Version = the .iopmod version word.

| # | File | Bytes | Module name / version | Owner | What it does | PS2Recomp |
|---|---|---|---|---|---|---|
| - | IOPRP300.IMG | 275,345 | build 20031022-190110 | Sony (stock) | IOP replacement image for the reboot. ROMDIR: SYSMEM, LOADCORE, SIFCMD, SIFMAN, THREADMAN, IOMAN, MODLOAD, FILEIO, CDVDMAN, CDVDFSV, LOADFILE, TIMEMANI, ROMDRV, EESYNC, SYSCLIB, STDIO (16 IOP kernel modules) | reboot ignored; these are HLE |
| 1 | sio2man.irx | 6,641 | sio2man 0x0301 | Sony | SIO2 port manager (pads + memory cards) | interpreted |
| 2 | dbcman.irx | 15,653 | Dbc_Manager 0x0310 | Sony | device-data server for pads/cards (libdbc) | interpreted |
| 3 | sio2d.irx | 11,289 | sio2d 0x0303 | Sony | SIO2 device driver used by dbcman | interpreted |
| 4 | padman.irx | 45,925 | padman 0x0422 | Sony | controller driver (libpad) | interpreted |
| 5 | libsd.irx | 30,085 | Sound_Device_Library 0x0303 | Sony | SPU2 sound library | interpreted |
| 6 | sdrdrv.irx | 9,161 | sdr_driver 0x0401 | Sony | libsdr RPC server ("SDR driver version 4.0.1 (C) SCEI") | interpreted |
| 7 | cdvdstm.irx | 33,521 | cdvd_st_driver 0x0202 | Sony | CD/DVD streaming (music/FMV) | interpreted |
| 8 | rtfssiop.irx | 32,048 | (no module info) | RenderWare side (uses __rwaSemaphoreSignal) | RenderWare file system, IOP side | interpreted |
| 9 | rwa.irx | 164,352 | renderware_audio_spu2 0x0116 | RenderWare Audio | sound mixing/streaming on the IOP (rwaRPCDMA*) | interpreted |
| 10 | mc2_d.irx | 20,269 | mc2_d 0x0330 | Sony | memory card driver (libmc2), loaded later by the save code | interpreted |

All ten IRX together: 368,944 bytes.

None is Climax's own code. The two RenderWare modules are not Sony's, but they are stock middleware, not game code.

## 4. VU microcode (inside the main ELF)

`.vutext` (0x329F40-0x338210, 58,064 bytes) holds **13 microprograms**, listed by the DVP overlay table in the ELF
(`.DVP.ovlytab`). The 38 `.DVP.overlay` sections are linker copies of the same code, not loaded.

| Program id | Bytes | Instruction pairs | Likely |
|---|---|---|---|
| 345815251 | 11,664 | 1,458 | VU1 RenderWare pipeline (uploaded in 2 KB pieces) |
| 345812819 | 9,040 | 1,130 | VU1 pipeline |
| 172908627 | 8,784 | 1,098 | VU1 pipeline |
| 86454067 | 8,960 | 1,120 | VU1 pipeline |
| 345814483 | 8,320 | 1,040 | VU1 pipeline |
| 1310985619 | 512 | 64 | small helper |
| 1310985875 | 624 | 78 | small helper |
| 949002643 | 352 | 44 | small helper |
| 949002899 | 400 | 50 | small helper |
| 2622082691 | 48 | 6 | small helper |
| 1155961123 | 1,408 | 176 | small helper |
| 3016489043 | 4,080 | 510 | VU0 image (two parts, second part "unknvma") |
| 3655776339 | 3,856 | 482 | VU0 image (two parts) |

The EE code uses VU0 micro mode: 40 VCALLMS calls (0x2A46CC-0x2A5388 and 0x2C57A0-0x2D4F08, targets 0x0-0xE68),
and the runtime notes the game swaps two VU0 images (RenderWare's frustum test and another) with VIF0 MPG uploads.
Which of the small programs go to VU0 vs VU1 was not traced. `.vudata` is 0xC0 bytes of data.

PS2Recomp: **not translated by the recompiler.** VU1 and VU0 micro code run in the VU interpreter / pair-decoder
core, plus the per-game compiled VU1 blocks (patch 0048 and later, `ps2_vu1_blocks.inc` from vu1_blocks.txt).
In the librw port this is the code that librw's own pipelines replace, so it is not decomp scope either.

## What the decomp has to cover

- **EE:** SLUS_217.31 only (9,652 functions). Sony/RenderWare library functions inside it can be matched to
  known libraries instead of hand-written.
- **IOP:** nothing to decompile (all stock Sony or RenderWare, 369 KB of IRX). A native port replaces these with PC code (pads, memory card = save files,
  sound = RWA/LIBSD behaviour, streaming).
- **VU:** nothing to decompile for the librw port; for a faithful software path, the 13 programs above.

## Whole disc

| Path | What | Code? |
|---|---|---|
| SYSTEM.CNF (57 bytes) | `BOOT2 = cdrom0:\SLUS_217.31;1`, VER 1.00, NTSC | no |
| SLUS_217.31 | main program | yes (the decomp) |
| MODULES/ | 10 IRX + IOPRP300.IMG | yes, stock IOP code (above) |
| SH.arc, IGC.arc | game data, cutscenes | no |
| MOVIES/ | 68 .pss FMVs (1.8-84 MB) | no |
| MUSIC/ | 62 .rws music streams (0.74-16.5 MB) | no |

No other ELF, ERX, BIN or IMG file exists on the disc.

## Copies of the IOP files

All 11 files from MODULES/ are kept in `disc-modules/` (uploaded by 2026-11-18; sizes match the disc scan;
SHA-1 in `disc-modules/SHA1SUMS.txt`). For reference only, for the native sound/streaming code later.
rtfssiop.irx still has its symbol table (RwFS*/RtFs* function names, built with "MW MIPS C Compiler 2.4.1.01"),
which makes it easy to read.
