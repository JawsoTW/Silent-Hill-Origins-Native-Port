/* port 9700 (12-17: "can you work on native memory at the same time?"): the PS2's big memories (main RAM 32 MB,
   IOP RAM 2 MB, GS memory 4 MB) come straight from the operating system, already zeroed, instead of new[] + memset.
   The memset wrote every byte at start, so all 38 MB sat in RAM from the first second even where the game never
   looks. Memory the system hands out zeroed costs RAM only when a page is first written, and the game sees the same
   zeros. Every 30 s the log says how much of each block is really in RAM ("[mem] port 9700: ...").
   Plain C. PS2X_9700_OFF=1: new[] + memset as before (no 30 s line then: every page is in RAM).
   PS2X_9700_QUIET=1: no 30 s line.

   port 9701: CODE PAGE CHECK (test only). The game's code is native now, so the old MIPS code copied into main RAM
   (0x100000 up, about 2.2 MB) should never be read. With PS2X_9701_GUARD=1 those pages are locked ~10 s after start;
   the first read or write of each page is caught, written to the log with who did it, and that page is unlocked
   again, so the game carries on. A clean playthrough with no "[mem] port 9701: ... touched" lines means the pages can
   be given back later. Windows only; needs 9700 on. Off by default.
   port 9702: the code page check locks only the game's MIPS code (.text, 0x100000-0x329F34; PS2X_9701_GUARD_END=hex
   for another end): the loader's one segment also holds the VU programs and the game's data, and locking those froze
   the 12-17 run (a disc read into a locked page). Files read into PS2 memory open their pages first
   (ps2xMemOpen9702). FIRST-TOUCH FINDER (test only): PS2X_9702_FIRST=1 locks every page of the PS2 memories that
   nothing has touched yet, right after the game is loaded; each first touch is summed by the place in sho.exe that
   made it, and at 3 s and every 30 s the log lists the places ("[mem] port 9702: ..."), to find what fills all of
   main RAM and GS memory at start.

   port 9703: CALL SITES FROM A TABLE. Hand-written game code finds the jal it stands for (5514 / 5515) by reading the
   old MIPS code from its entry to the next function. Now the jal instructions of the code are put in a sorted table
   once, the first time one is asked for, and looked up there, so the old code isn't read during play (the step
   before giving its pages back). Same answer: the last of the jals to fn in [from, end) and how many there were.
   PS2X_9703_OFF=1: the code is read as before.

   port 9704: SEARCHES PASS OVER UNWRITTEN RAM. the 12-17 9702 run: 23 MB of the 32 MB main RAM came into RAM
   only because the BUTTON ICONS font search (0221 / 0225, ps2xFontTexFind) read every byte from 0x100010 up at the
   first menu (and again every 5 s while not found), and the button texture search read from 0. Main RAM is now made
   with a write watch (Windows), and those searches skip every page the game never wrote (all zeros there: nothing
   to find). 5408's call-site search uses 9703's table. PS2X_9704_OFF=1: no write watch, searches read all as before.
   Elsewhere (no write watch): the searches read all, as before.

   port 9705: CODE PAGES HANDED BACK. the 12-17 guard run on 9704: 0 of the 553 code pages (0x100000-0x329000,
   2.2 MB) were touched after loading. 20 s after start (then every 30 s, only if some came back) they are taken out
   of the program's RAM (Windows: VirtualUnlock on unlocked pages; Linux: MADV_PAGEOUT). The content is kept by the
   system, so a read later still sees the code; it only comes back into RAM. Not while the 9701 check runs.
   PS2X_9705_OFF=1: the code stays in RAM.

   port 9706: IDLE BLOCKS HANDED BACK. With the GS front end off (9605) and 9608 (texture uploads not copied), nothing
   uses the 4 MB GS memory after boot; 9608 says so (ps2xMemBlockIdle9706("GS memory")) and the block is handed back
   the same way as 9705, at the next 30 s tick (and again if something used it since). The content is kept, so a GS
   -> EE readback still reads the right bytes. PS2X_9608_OFF / PS2X_5527_OFF: 9608 doesn't run, the block stays.
   PS2X_9706_OFF=1: nothing handed back.
   port 9707 (test only): PS2X_9707_WHO=1 locks a block right after 9706 hands it back; the first touch of each page
   is summed by the place in sho.exe that made it, in the 9702 lines every 30 s (the 12-17 run: the GS memory
   came back in full within 30 s twice).

   port 9708: FREED GAME HEAP PAGES GIVEN BACK. The game's own malloc (newlib, _free_r 0x31D808 in decomp) keeps
   freed memory in its free chunks, and those pages stayed in the program's RAM after a room's data was freed. At the
   end of each free, the whole pages that overlap the freed chunk and lie inside the free chunk it ends up in (past
   its 16 header bytes) are given back (Windows MEM_RESET + VirtualUnlock; Linux MADV_FREE), when that is at least
   16 KB. malloc never reads that part of a free chunk; the game gets a fresh page when it uses the memory again (as
   on a PS2, newly allocated memory holds no promised values). Skipped while the 9701 / 9702 checks run. Every 30 s:
   "[mem] port 9708: N game heap frees gave back X MB so far". PS2X_9708_OFF=1: kept.

   port 9709 (log only): the GS memory kept being filled again with the GS front end off (the 12-17 run 227, no
   F9; 9707: written from inside the OpenGL driver). GSGpuBackend::MirrorFromGpuUnlocked (the whole 4 MB read back from
   the GPU) now logs who asked: "[mem] port 9709: ...; callers: sho.exe+0x..." (the first 12, then every 100th).
   PS2X_9709_OFF=1: no lines.
   port 9710: 9709 logs one line for each different set of callers (then every 100th call of that set), not just the
   first 12 calls (the 12-17 run: those were all the GPU self-test at start; the later fills went unnamed).

   port 9711 (full rewrite path, step 1: the window): main RAM is the bottom 32 MB of one reserved 256 MB range;
   the rest (guest 0x02000000-0x0FFFFFFF) is kept for the native arenas of step 2, uncommitted (costs nothing).
   Guest addresses become offsets through ps2xRamOff9711 (runtime/ps2_memory_constants.h), which still wraps at 32 MB
   until step 2 opens more of the window. PS2X_9711_OFF=1: a plain 32 MB block.
   port 9713 (step 2): THE GAME HEAP IN THE WINDOW. SetupHeap gives the game's malloc (newlib sbrk) guest
   0x02000000 up, the same size it had at the top of PS2 RAM; ps2xMemWindowGrow9713 opens those pages and
   g_ps2xRamBytes9711 grows with them. The old heap range in PS2 RAM is left unused. PS2X_9713_OFF=1: as before. */
#ifndef PS2X_MEM_9700_H
#define PS2X_MEM_9700_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* a zeroed block of `bytes` from the system, named for the 30 s line (a string that lives for the whole run).
   NULL when 9700 is off or the system said no: the caller makes it the old way. */
void *ps2xMemBlockAlloc9700(size_t bytes, const char *name);
/* gives back a block made above: 1 if it was one of ours (and is now freed), 0 if not (the caller deletes it) */
int ps2xMemBlockFree9700(void *p);
/* port 9701: a code region the ELF loader put into main RAM (host address and size), for the code page check */
int ps2xMemWindowGrow9713(const void *p, size_t newBytes); /* port 9713: open more of main RAM's window */
extern uint32_t g_ps2xRamBytes9711; /* port 9711 / 9713: the window's part in use (32 MB + the game heap) */
/* port 9713: ps2xRamOff9711 for C files (the same rule as runtime/ps2_memory_constants.h) */
static inline uint32_t ps2xRamOffC9713(uint32_t addr)
{
    const uint32_t o = addr & 0x0FFFFFFFu;
    return o < g_ps2xRamBytes9711 ? o : (addr & 0x01FFFFFFu);
}
void ps2xMemBlockIdle9706(const char *name); /* port 9706: name as given to ps2xMemBlockAlloc9700 */
void ps2xMemHeapFreed9708(const uint8_t *rdram, uint32_t chunk, uint32_t chunkEnd, uint32_t freedLo,
                          uint32_t freedHi); /* port 9708: from _free_r (guest addresses) */
void ps2xMemStackLine9709(const char *what); /* port 9709: one log line with the native callers */
void ps2xMemCodeRegion9701(void *p, size_t bytes);
/* port 9702: a file is about to be read into [dst, dst + bytes): pages locked by the checks are opened first (a read
   by the system into a locked page would fail, not be caught). Nothing when no check is on. */
void ps2xMemOpen9702(void *dst, size_t bytes);
/* port 9703: the jals equal to `jal` at PS2 addresses in [from, end): *found = how many, *site = the last one.
   0 when the table can't answer (off, or the range isn't in it): the caller reads the code as before. */
int ps2xJalSites9703(const uint8_t *rdram, uint32_t from, uint32_t end, uint32_t jal, uint32_t *site, uint32_t *found);
/* port 9704: map[i] = 1 for each 4 KB page of the block at p that was ever written. 0 = can't say (no write watch on
   that block, off, not Windows): the caller treats every page as written. */
int ps2xMemWrittenMap9704(const void *p, size_t bytes, unsigned char *map, size_t mapPages);
#ifdef __cplusplus
}
#endif
#endif
