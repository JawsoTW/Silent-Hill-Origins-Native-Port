# What each IOP module does (Silent Hill: Origins, SLUS_217.31)

Made 2026-11-18 from the copies in `disc-modules/` (the disc), the main ELF, and the game log
(`recomp_run.log`, 2026-11-04). This follows on from CODE_FILES.md. Read-only notes; no code was changed.

The IOP is the PS2's second CPU. The game hands it the slow jobs: reading the disc, sound, controllers and the
memory card. The EE (main program) talks to it in two ways: **RPC calls** (the EE calls a numbered function on a
numbered server and waits) and **SIF commands** (small one-way messages, either direction).

How they depend on each other (an arrow means "uses"):

```
padman ─┐
sio2d ──┼─> sio2man                 (controller/memory-card port)
mc2_d ──┴─> sio2d, dbcman, sio2man
dbcman                              (sends pad/card results back to the EE)
sdrdrv ──> libsd                    (Sony sound RPC)
rwa ─────> libsd                    (RenderWare audio, the game's real sound engine)
rtfssiop ─> cdvdman (in IOPRP)      (RenderWare file reads)
cdvdstm ──> cdvdman (in IOPRP)      (disc streaming)
everything ─> IOP kernel modules in IOPRP300.IMG (memory, threads, SIF, file I/O)
```

Code size = bytes of `.text`; "functions" = count of `jr ra` returns, a rough function count.

## Summary table

| Module | File bytes | Code bytes | ~Functions | Made by | Talks to EE by | Native port needs |
|---|---|---|---|---|---|---|
| rwa.irx | 164,352 | 120,784 | ~560 | RenderWare (Criterion) | SIF commands + DMA | **yes: copy its behaviour** (sound engine) |
| rtfssiop.irx | 32,048 | 16,176 | ~117 | RenderWare | RPC 0x525446 ("RTF") | no: plain file reads on PC |
| cdvdstm.irx | 33,521 | 17,024 | ~57 | Sony | used through cdvdman | maybe: stream timing for music/FMV |
| libsd.irx | 30,085 | 19,376 | ~81 | Sony | none directly | reference for SPU2 behaviour |
| sdrdrv.irx | 9,161 | 4,912 | ~65 | Sony | RPC 0x80000701 | small: the few calls it gets |
| padman.irx | 45,925 | 32,752 | ~315 | Sony | RPC 0x80000100/0x80000101 | no: PC controller input |
| dbcman.irx | 15,653 | 8,864 | ~110 | Sony | RPC 0x80001300 | no |
| sio2d.irx | 11,289 | 6,944 | ~41 | Sony | none directly | no |
| sio2man.irx | 6,641 | 3,904 | ~77 | Sony | none directly | no |
| mc2_d.irx | 20,269 | 13,344 | ~108 | Sony | through dbcman | no: save files on PC |
| IOPRP300.IMG | 275,345 | (16 modules) | — | Sony | — | no |

## The modules one by one

### rwa.irx: RenderWare Audio (the game's sound engine)
- Module name `renderware_audio_spu2`, version 0x0116. Biggest module by far; symbols stripped.
- Does all of the game's sound on the IOP: plays sound effects and music voices on the SPU2, mixes and streams
  audio data, and moves sample data into sound RAM. The EE side (RenderWare Audio in the main ELF) sends it
  commands; MUSIC/*.rws files are its streams.
- Talks to the EE with **SIF commands**, not a normal RPC server: in the log the EE sends ~93 command packets
  with data attached ("RwaRPCTransfer"), and the IOP sends ~350 replies/notifications back (cid 1 and 4).
- Uses libsd for the actual SPU2 register and DMA work.
- Known quirks (strings): "Dropped access IRQ", "DMA command queue FULL! Discarding oldest command!",
  EE-to-sound-RAM and sound-RAM-to-IOP DMA are "not implemented"; it polls an empty job queue in an idle thread
  (that's why PS2Recomp needed the idle-loop skip, patch notes).
- **Native port:** this is the one to study. The PC sound code must do what this does: same voice handling,
  volumes, looping, stream timing.

### rtfssiop.irx: RenderWare file system, IOP side
- Module name `rtfsiop` (no version info). Built with "MW MIPS C Compiler 2.4.1.01" and **still has its 68
  function names**, so it is easy to read: RwFSOpenFile, RwFSReadFile, RwFSSeekFile, RwFSReadThread,
  RwFSTransferToEE, RwFSSearchTOC, _ReadTOC, RtFsAsyncFopen/Fread/Fseek, TkSkyIOPFSystem*...
- Opens and reads files for the EE (SH.arc, IGC.arc, etc.) with background threads and a ring buffer, then DMAs
  the data to the EE. Reads the disc's table of contents itself. Also supports host: and HDD paths (dev builds).
- RPC server **0x525446** (the letters "RTF"). Busiest IOP server in the log: 402 calls, 385 of them function 5
  (read), plus open (3), close (7), seek (6) and setup (1, 4).
- **Native port:** not needed; fopen/fread does the same job. Only the order and size of reads might matter
  for loading screens.

### cdvdstm.irx: disc streaming
- Module name `cdvd_st_driver`, version 0x0202 (Sony). Exports one small library (`cdvdstm`).
- Streams data off the disc into a ring buffer without stopping (sceCdStream: "Stream Buffer 1Bank %dbyte
  %dbanks"), with retry on read errors. Has EE-stream and DA-stream (audio) modes.
- Used for the long continuous reads: FMVs (MOVIES/*.pss) and probably music (.rws).
- **Native port:** not needed as code. Only how much is buffered might matter to copy the original timing.

### libsd.irx: Sony sound library
- Module name `Sound_Device_Library`, version 0x0303. Exports the libsd library (~30 functions).
- Low-level SPU2 access: voice registers, volumes, reverb (effect) settings, sound-RAM DMA, SPU2 interrupts.
  Used by both rwa and sdrdrv.
- **Native port:** reference only, for what the SPU2 settings mean (reverb, ADSR envelopes).

### sdrdrv.irx: Sony sound RPC server
- Module name `sdr_driver`, version 0x0401 ("SDR driver version 4.0.1 (C) SCEI").
- Lets the EE call libsd remotely (libsdr). RPC server **0x80000701** (and 0x80000704 for callbacks).
- Used lightly: 75 calls in the log, mostly function 0x8100 (67 times; a single-register/attribute set) plus init
  (0x8000, 0x8010, 0x80E0). The main sound work goes through rwa instead.
- **Native port:** only those few settings (probably master volume / effect setup) need copying.

### padman.irx: controller driver
- Module name `padman`, version 0x0422 (libpad). Exports a library (~14 entries).
- Reads the controllers every frame (vblank), handles analog mode, pressure-sensitive buttons and vibration,
  and DMAs the results to the EE. RPC servers **0x80000100 / 0x80000101**.
- **Native port:** replaced by PC controller input (already done in the PC build's input code).

### dbcman.irx: device-data manager
- Module name `Dbc_Manager`, version 0x0310 (libdbc). RPC server **0x80001300** (0x8000131C/0x8000131E for its
  device sockets). Called twice at start-up in the log.
- Links "devices" (pad, memory card) to their drivers and passes their data to the EE ("dbcman: Connect DepNo").
- **Native port:** not needed.

### sio2man.irx: SIO2 port manager
- Module name `sio2man`, version 0x0301. Runs the SIO2 hardware (the controller/memory-card ports) with DMA and
  interrupts. Used by padman, sio2d and mc2_d.
- **Native port:** not needed.

### sio2d.irx: SIO2 device driver
- Module name `sio2d`, version 0x0303. Sits between sio2man and the drivers; detects what's plugged in, handles
  "refresh request from EE". Uses secrman (MagicGate security) for the memory card.
- **Native port:** not needed.

### mc2_d.irx: memory card driver
- Module name `mc2_d`, version 0x0330 (libmc2). Loaded later by the save code (log id 10, not at boot).
- Reads/writes the memory card: directories, files, card type and the save-icon checks. Uses dbcman, sio2d,
  sio2man and secrman.
- **Native port:** replaced by save files on disk (the PC build already has gamedata\saves).

### IOPRP300.IMG: IOP replacement image
- Build tag "20031022-190110", 275,345 bytes. The game reboots the IOP with this image at start-up so the IOP
  runs these newer Sony modules instead of the ones in the console's ROM.
- Holds 16 IOP kernel modules: SYSMEM (memory), LOADCORE (module loader), SIFCMD + SIFMAN (EE link),
  THREADMAN (threads), IOMAN + FILEIO (file I/O), MODLOAD + LOADFILE (load modules/ELFs), CDVDMAN + CDVDFSV
  (disc drive and its EE server), TIMEMANI (timers), ROMDRV, EESYNC, SYSCLIB (C library), STDIO (printf).
- PS2Recomp doesn't run these; it provides the same services in C++.
- **Native port:** not needed.

## What this means for the native game

- Nothing on the IOP needs decompiling.
- **Must copy behaviour:** rwa.irx (all sound), plus the handful of sdrdrv calls. Keep libsd as the reference for
  SPU2 terms.
- **Replace with normal PC code:** files (rtfssiop, cdvdstm), controllers (padman, dbcman, sio2*), saves (mc2_d).
- Not looked at yet: the EE side of RenderWare Audio in the main ELF (what each rwa command means). That is the
  next step for the sound port.
