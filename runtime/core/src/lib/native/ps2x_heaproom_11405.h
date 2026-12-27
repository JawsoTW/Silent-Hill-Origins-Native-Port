/* port 11405 (autotest runs 016-030, PSP Vulkan, 12-23/24): Level Select DARK STREETS in PSP mode froze in its first
   frame. The chain, each step proven by a log port: the Magnum ammo pickup TO_DS_W_MagumAmmo1 (11403) is set up
   with both its models copied by RpClumpClone; the copy's frame hierarchy step RwFrameCloneHierarchy asks _malloc_r
   for 57399 bytes and gets NULL (11404); the copy gives NULL, SetupItem_191B50 hands clump 0 to RpWorldAddClump, and
   RenderWare walks RAM 0x8 / 0x10 / 0x18 as the clump's lists forever (11400 / 11401). newlib's malloc (dlmalloc)
   only gives NULL for a small block when sbrk refuses: the heap end reached EndOfHeap. The game heap was full.
   WHY IT STILL HAD A LIMIT: 9713 moved the game heap out of PS2 RAM into the memory window (guest 0x02000000 up, 256
   MB reserved) but on purpose kept it at the PS2's size (~23.5 MB, EndOfHeap = that end); no later port lifted it.
   PSP mode's bigger rooms, characters and textures, plus Level Select's 47 starting items, filled it.
   FIX: the game heap has no PS2 limit any more: it may grow through the whole window (to guest 0x10000000). Before
   each _sbrk_r (0x31F6D8, the call the game's malloc makes) that would pass the opened part, the window opens more,
   1 MB at a time (pages take RAM only once written), and EndOfHeap follows. A shrink (malloc_trim) keeps the pages
   open; 9708 already gives freed pages back. LOG "[mem] port 11405": the first time the heap passes the PS2's size,
   each new 4 MB above it, and any refusal (only at the window's end). Also a HEAP WALK line each time the heap end
   reaches a new MB past 16 MB (max 48): blocks in use / free by size, the largest free block and the 8 biggest blocks
   in use, so a PS2-mode and a PSP-mode run at the same spot show WHAT fills the heap. PS2X_11405_OFF=1: the PS2's
   size, as before.
   Plain C; System.cpp calls it from SetupHeap / EndOfHeap, the _sbrk_r hook is in ps2_runtime.cpp. */
#ifndef PS2X_HEAPROOM_11405_H
#define PS2X_HEAPROOM_11405_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* 1 unless PS2X_11405_OFF=1 */
int ps2xHeapRoomOn11405(void);
/* System.cpp (SetupHeap, 9713): the heap is guest base.. with the PS2's size ps2Bytes opened; windowEnd = the
   window's last guest byte + 1. rdram = main RAM's block (for ps2xMemWindowGrow9713). */
void ps2xHeapSet11405(const void *rdram, uint32_t base, uint32_t ps2Bytes, uint32_t windowEnd);
/* EndOfHeap: the heap's end as opened now, 0 when 11405 is not in charge (off, or no window heap) */
uint32_t ps2xHeapLimit11405(void);
/* before _sbrk_r: the heap end now and the increment asked; opens more of the window when needed */
void ps2xHeapBeforeSbrk11405(uint32_t heapEnd, uint32_t increment);
/* after _sbrk_r: writes a log line into out and returns 1 when there is one to print, else 0 */
int ps2xHeapAfterSbrk11405(uint32_t heapEnd, uint32_t increment, int refused, char *out, size_t outSize);
#ifdef __cplusplus
}
#endif
#endif
