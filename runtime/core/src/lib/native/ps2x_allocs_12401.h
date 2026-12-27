/* port 12401 (arenas, step 1: measure first). Plain C, log only.

   Before anything moves onto the frame and room arenas (8700-8706), this counts what is asked for, per game frame:
   - the PC side: every C++ new of the whole program (5910's operator new), with who asked (the caller's place in
     sho.exe), and
   - the game side: the game's operator new (0x2023C0, with the game function that asked: its return address, which
     the game map turns into a name), by where it came from (small pool, medium pool, malloc), and the game's own
     malloc (9715) called from anywhere.
   One line every 30 s and one at each loading screen: per frame on average and at most, and the 6 callers that asked
   most often. Callers that ask every frame are the frame arena's users; callers that ask only around a loading screen
   are the room arena's.
   The counts are kept per thread and added to the shared ones every 256 calls, so the cost is a few additions per new.
   PS2X_12401_OFF=1: nothing counted, no lines.
   Port 12405: one new in 64 also records 4 steps of its call chain; one more line names the 8 busiest chains
   ("[mem] port 12405: PC new call chains"). PS2X_12405_OFF=1: no chains.  */
#ifndef PS2X_ALLOCS_12401_H
#define PS2X_ALLOCS_12401_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

int ps2xAlloc12401On(void);

/* a C++ new of n bytes; caller = its return address in this program */
void ps2xAlloc12401Host(size_t n, uintptr_t caller);

/* the game's operator new (0x2023C0): from = 0 small pool, 1 medium pool, 2 malloc, 3 failed; ra = the game's caller */
void ps2xAlloc12401Game(uint32_t size, uint32_t ra, int from);

/* the game's malloc (9715's ps2xMalloc9715), any caller */
void ps2xAlloc12401GameMalloc(uint32_t size);

/* the game shows a new frame (0203's display flip, game thread); loads = 5908's loading screen count */
void ps2xAlloc12401Frame(unsigned long long loads);

#ifdef __cplusplus
}
#endif

#endif
