#ifndef PS2X_MALLOC_9715_GLUE_H
#define PS2X_MALLOC_9715_GLUE_H
// port 9715 (native memory): the game's malloc family (_malloc_r, _free_r, _realloc_r, _calloc_r, _memalign_r,
// _malloc_trim_r) runs as plain C (runtime native/ps2x_malloc_9715.c) over the same game memory, so every address and
// every chunk header is the one the code below would have made. What stays with the game: its malloc lock (0x3155B0 /
// 0x315610, its threads wait on it) and its sbrk (_sbrk_r 0x31F6D8: heap end 0x687544 and errno). PS2X_9715_OFF=1:
// the hand-written code below runs as before. Both work on the same memory, so mixing them is safe.
#include "decomp_d.h"

extern "C"
{
    // the same layout as Heap9715 in native/ps2x_malloc_9715.h (plain C)
    typedef struct Heap9715
    {
        uint8_t *ram;
        uint32_t (*sbrk)(void *user, uint32_t incr);
        void *user;
    } Heap9715;
    int ps2xMalloc9715On(void);
    uint32_t ps2xMalloc9715(Heap9715 *h, uint32_t bytes);
    void ps2xFree9715(Heap9715 *h, uint32_t mem);
    uint32_t ps2xRealloc9715(Heap9715 *h, uint32_t oldmem, uint32_t bytes);
    uint32_t ps2xCalloc9715(Heap9715 *h, uint32_t n, uint32_t size);
    uint32_t ps2xMemalign9715(Heap9715 *h, uint64_t align, uint64_t bytes);
    uint32_t ps2xMallocTrim9715(Heap9715 *h, uint32_t pad);
}

namespace ps2x_malloc_9715
{
    struct GameSide
    {
        uint8_t *rdram;
        R5900Context *ctx;
        PS2Runtime *runtime;
        uint32_t reent;
    };
    // the game's _sbrk_r (reent, incr): old heap end, or 0xFFFFFFFF
    inline uint32_t gameSbrk(void *user, uint32_t incr)
    {
        GameSide *s = static_cast<GameSide *>(user);
        return ps2x_decomp_d::jal(s->rdram, s->ctx, s->runtime, 0x31F6D8u, {s->reent, incr});
    }
    // f(Heap9715 *) under the game's malloc lock, as the game's own functions hold it
    template <class F>
    inline uint32_t locked(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime, uint32_t reent, F f)
    {
        GameSide side{rdram, ctx, runtime, reent};
        Heap9715 h{rdram, &gameSbrk, &side};
        ps2x_decomp_d::jal(rdram, ctx, runtime, 0x3155B0u, {reent});
        const uint32_t r = f(&h);
        ps2x_decomp_d::jal(rdram, ctx, runtime, 0x315610u, {reent});
        return r;
    }
}
#endif
