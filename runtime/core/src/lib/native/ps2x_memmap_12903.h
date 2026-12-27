/* port 12903 (12-24, on-hold list: RAM/VRAM cuts and allocation trimming; measure first): where the game's RAM
   goes on Linux, by owner, from the system's own map of the program (/proc/self/smaps). Windows has 5905's "[mem]
   where" line; Linux had only the totals. Log only; changes nothing the game does. Plain C.

   Every 60 s (and once 20 s after start), on its own thread, one "[mem] port 12903" line: in RAM (Rss) and private
   (written) MB for the game's own file, each library by name (the GPU driver's, SDL's, the C library's), the C heap,
   the GPU's own memory mapped into the program (/dev/dri, /dev/nvidia*), shared memory, thread stacks, and the
   other private blocks by size (under 1 MB, 1-16 MB, 16 MB and up) with the five biggest (reserved / in RAM), so the
   1 GB reserve and the 16 / 32 MB blocks seen on Windows can be named here. Also the C heap's own count (mallinfo).
   Linux only (elsewhere nothing). PS2X_12903_OFF=1: off. */
#ifndef PS2X_MEMMAP_12903_H
#define PS2X_MEMMAP_12903_H
#ifdef __cplusplus
extern "C" {
#endif

/* once a game frame from the game thread; starts the logging thread the first time */
void ps2xMemMap12903GameFrame(void);

#ifdef __cplusplus
}
#endif
#endif
