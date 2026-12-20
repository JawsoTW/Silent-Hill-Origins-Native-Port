/* port 9715 (native memory, full rewrite path step 3, first area: the C library's malloc). Plain C.

   The game's malloc is newlib's (dlmalloc 2.6, mallocr.c): _malloc_r 0x31D0D8, _free_r 0x31D808, _realloc_r 0x31DC70,
   _calloc_r 0x31E1F0, _memalign_r 0x31E2B0, _malloc_trim_r 0x31DB00 and malloc_extend_top 0x31CE70. Until now they ran
   as hand-written C++ that reads and writes game memory through the game's registers (decomp\src). Here they are plain
   C functions over the same memory: the same chunk headers, the same bins (av = 0x6870C8), the same choices, so every
   address they hand out is the one the game's own code would have handed out. Two things still go to the game: the
   malloc lock (its threads wait on it, taken by the decomp files around these calls) and sbrk (its heap end and
   errno, through Heap9715). memcpy / memset are the C library's.

   The decomp files call these when ps2xMalloc9715On() (PS2X_9715_OFF=1: the old hand-written code). Heap9715 says
   where game memory is and how to ask the game for more (sbrk). */
#ifndef PS2X_MALLOC_9715_H
#define PS2X_MALLOC_9715_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Heap9715
{
    uint8_t *ram; /* main RAM (guest address 0 = ram[0]; the window above it, ports 9711 / 9713) */
    /* the game's _sbrk_r (0x31F6D8): moves the heap end by incr (two's complement for a shrink); returns the old end,
       or 0xFFFFFFFF when it can't */
    uint32_t (*sbrk)(void *user, uint32_t incr);
    void *user;
} Heap9715;

int ps2xMalloc9715On(void);

/* all of them: guest addresses in and out, 0 = none (as the game's) */
uint32_t ps2xMalloc9715(Heap9715 *h, uint32_t bytes);
void ps2xFree9715(Heap9715 *h, uint32_t mem);
uint32_t ps2xRealloc9715(Heap9715 *h, uint32_t oldmem, uint32_t bytes);
uint32_t ps2xCalloc9715(Heap9715 *h, uint32_t n, uint32_t size);
uint32_t ps2xMemalign9715(Heap9715 *h, uint64_t align, uint64_t bytes);
uint32_t ps2xMallocTrim9715(Heap9715 *h, uint32_t pad); /* 1 = pages given back */
void ps2xMallocExtendTop9715(Heap9715 *h, uint32_t nb);   /* more room at the top from sbrk */

#ifdef __cplusplus
}
#endif

#endif
