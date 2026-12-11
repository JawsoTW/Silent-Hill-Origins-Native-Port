// 0x2D68E8 ReleaseModelSet (set): drops one reference (+0x6C); at 0 it frees each of the +4 0x60-byte models at +0 with 0x2A9C38,
// the array with 0x2B4B40, clears the count and hands set to the free hook at 0x7310D4; returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2D68E8, ReleaseModelSet, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t set64 = reg64(ctx, 4);
    const uint32_t set = static_cast<uint32_t>(set64);
    const uint32_t refs = g.ld32(set + 0x6C) - 1;
    g.st32(set + 0x6C, refs);
    if (refs != 0)
    {
        ret(ctx, 1);
        return;
    }
    for (uint32_t i = 0; i < g.ld32(set + 4); ++i)
        jal(rdram, ctx, runtime, 0x2A9C38u, {g.ld32(set) + i * 0x60});
    jal(rdram, ctx, runtime, 0x2B4B40u, {g.ld32(set)});
    g.st32(set + 4, 0);
    const uint32_t freeHook = g.ld32(0x730FC8u + 0x10C);
    setReg64(ctx, 4, set64);
    jal(rdram, ctx, runtime, freeHook);
    ret(ctx, 1);
}
