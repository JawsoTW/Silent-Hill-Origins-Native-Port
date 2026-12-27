/* port 12100 (12-24: "Do this automatically, we shouldn't have the ps2 limits any longer"): NO PS2 SIZE LIMITS
   LEFT IN THE NATIVE PIECES. The dark streets freeze (11400-11405) came from a PS2 size nobody had written down: 9713
   moved the game heap into the memory window but kept the PS2's ~23.5 MB, and 11405 lifted it. This port goes through
   every piece that replaced a PS2 one and lifts each PS2 size that was left over; the ones kept on purpose are listed
   with the reason in core/PS2_LIMITS.md.
   Lifted here:
   1  THE RUNTIME'S OWN HEAP (thread stacks the game asks the kernel to make, SIF / GS / font packets, movie callback
      data, IOP-side allocations) was the 512 KB reserved at the top of the old game heap plus the gap up to the main
      stack. Since 9713 the game heap lives in the window and its old PS2 RAM range (~23.5 MB) was left empty: it is
      now given to the runtime's heap, so those allocations can't run out.
   2  MEMORY COPIES / FILLS (memcpy, memset ... through the C library stubs) were cut at 32 MB, disc reads tried with
      another register layout at 32 MB and SIF call sizes judged at 32 MB: now the window's part in use.
   3  GUEST ADDRESSES TURNED INTO OFFSETS WITH THE OLD 32 MB WRAP (the main thread's stack guard, the store watch,
      PS2X_WATCH_ADDR, the 4852 / 9509 sound logs and the frame call-chain reader): a game heap address (guest
      0x02000000 up since 9713) wrapped onto PS2 RAM. With 11405 the heap can pass 31 MB, where the wrap lands on the
      main thread's stack: false "[stack-guard]" reports. Now the window rule (ps2xRamOff9711), as everywhere else.
   PS2X_12100_OFF=1: all three as before. Plain C. */
#ifndef PS2X_LIMITS_12100_H
#define PS2X_LIMITS_12100_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
/* 1 = port 12100 on (default), 0 = PS2X_12100_OFF=1. Read in hot paths, so a plain int, set once at start. */
extern int g_ps2xLimits12100;
/* reads PS2X_12100_OFF and prints "[mem] port 12100: ..." once (PS2Memory::initialize) */
void ps2xLimitsInit12100(void);
/* the line for the runtime heap's new range (System.cpp, after 9713 moved the game heap) */
void ps2xLimitsHeapLine12100(uint32_t base, uint32_t end);
#ifdef __cplusplus
}
#endif
#endif
