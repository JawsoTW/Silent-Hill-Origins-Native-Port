// 0x1E1DD8 FreeOldestSlot_1E1DD8(): finds, in the used list at 0x33E6D8 (next +0), the free-able entry (+8 == 0)
// with the lowest age +0xC below the limit 0x33E6E8. Returns 0 when there is none. Otherwise rebuilds the used list
// (in reverse order) without it, releases its resource +0x10 (through the renderer's 0x730FC8 +0x10C when +0x14 is
// set, else 0x203448) and pushes it on the free list 0x33E6DC. An emptied used list clears the limit. Returns 1.
// The function list runs this entry on into the next function; only this first function is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E1DD8, FreeOldestSlot_1E1DD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x90);
    {
        uint64_t q[16];
        std::memcpy(q, &ctx->r[16], 128);
        const uint32_t offs[8] = {0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u, 0x10u}; // s0 .. s7
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0u), reg64(ctx, 31));
    }
    const uint32_t usedList = 0x33E6D8u, freeList = 0x33E6DCu, limit = 0x33E6E8u;
    int32_t best = static_cast<int32_t>(g.ld32(limit));
    uint32_t found = 0;
    for (uint32_t e = g.ld32(usedList); e != 0; e = g.ld32(e))
    {
        if (g.ld32(e + 8u) != 0)
            continue;
        const int32_t age = static_cast<int32_t>(g.ld32(e + 0xCu));
        if (age < best)
        {
            best = age;
            found = e;
        }
    }
    if (found == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t e = g.ld32(usedList);
    g.st32(usedList, 0);
    while (e != 0)
    {
        const uint32_t next = g.ld32(e);
        if (e != found)
        {
            g.st32(e, g.ld32(usedList));
            g.st32(usedList, e);
        }
        else
        {
            if (g.ld32(e + 0x14u) != 0)
                call(rdram, ctx, runtime, g.ld32(0x730FC8u + 0x10Cu), {g.ld32(e + 0x10u), static_cast<uint32_t>(best)}); // a1 still holds the lowest age
            else
                call(rdram, ctx, runtime, 0x203448u, {g.ld32(e + 0x10u), static_cast<uint32_t>(best)});
            g.st32(e, g.ld32(freeList));
            g.st32(freeList, e);
        }
        e = next;
    }
    if (g.ld32(usedList) == 0)
        g.st32(limit, 0);
    ret(ctx, 1);
}
