/* port 12400 (removing the PS2 scratchpad, VU and GS memory, step 0: measure first). Plain C, log only.

   One line every 30 s says who still uses the PS2's small memories, so each one is removed only once nothing does:
   - the scratchpad (16 KB), by 1 KB piece and by way in: the hand-written functions' ld / st (ps2x_decomp.h mem()),
     the runtime's reads and writes, host pointers to it (getMemPtr), the scratchpad DMA both ways, and DMA chains whose
     tags sit in it;
   - VU0 programs started (native 4839 or the interpreter), by code set and start address;
   - VU1: data unpacks skipped (5503) or done, and VU1 programs started;
   - sound: the most voices the game held at once (byte +0x600 + n of its voice table), of the PS2's 48.
   Counts are plain relaxed adds (no lock). PS2X_12400_OFF=1: nothing counted, no lines. */
#ifndef PS2X_HWUSE_12400_H
#define PS2X_HWUSE_12400_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum
{
    PS2X_SPR12400_DECOMP = 0, /* hand-written functions' mem() / ld / st */
    PS2X_SPR12400_LOADSTORE,  /* the runtime's PS2Memory read / write */
    PS2X_SPR12400_HOSTPTR,    /* getMemPtr / getConstMemPtr handed out a scratchpad pointer */
    PS2X_SPR12400_DMA_FROM,   /* scratchpad -> RAM DMA (channel 8) */
    PS2X_SPR12400_DMA_TO,     /* RAM -> scratchpad DMA (channel 9) */
    PS2X_SPR12400_CHAIN,      /* a DMA chain tag read from the scratchpad */
    PS2X_SPR12400_WAYS
};

/* counts by way and by 1 KB piece (index = scratchpad offset >> 10) */
extern uint64_t g_ps2xSpr12400[PS2X_SPR12400_WAYS][16];
extern int g_ps2xUse12400Off; /* 1 once PS2X_12400_OFF=1 is read (at the first frame) */
int ps2xUse12400On(void);

static inline void ps2xUse12400Spr(int way, uint32_t offset)
{
    if (g_ps2xUse12400Off)
        return;
    __atomic_fetch_add(&g_ps2xSpr12400[way][(offset >> 10) & 15u], 1u, __ATOMIC_RELAXED);
}

/* a VU0 program started: image (vu0native::Image, -1 none), its start address, native = 1 when 4839 ran it */
void ps2xUse12400Vu0(int image, uint32_t start, int native);
/* VU1 data unpack: bytes, skipped = 1 when 5503 stepped over it */
void ps2xUse12400Vu1Unpack(uint32_t bytes, int skipped);
/* a VU1 program started */
void ps2xUse12400Vu1Run(void);
/* the game's voices held right now (sound thread) */
void ps2xUse12400Voices(uint32_t held);
/* each game frame (0203's display flip, game thread): writes the line every 30 s */
void ps2xUse12400Frame(void);

#ifdef __cplusplus
}
#endif

#endif
