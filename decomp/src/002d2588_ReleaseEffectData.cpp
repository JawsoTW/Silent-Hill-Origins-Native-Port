// 0x2D2588 ReleaseEffectData (fx): drops one use (+0x74) of the data e = fx->+0x40; at the last one frees its +0x10 0x60-byte models at +0xC
// (0x2A9C38 each), the array (0x2B4B40), the buffers +0x14, +0x18, +0x24, +0x20, +0x28 (only when +0x14 is set) and e itself
// with the free hook at 0x7310D4, and clears fx->+0x40; returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2D2588, ReleaseEffectData, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fx = arg(ctx, 0);
    const uint32_t e = g.ld32(fx + 0x40);
    const uint32_t uses = g.ld32(e + 0x74);
    g.st32(e + 0x74, uses - 1);
    if (uses >= 2)
    {
        ret(ctx, 1);
        return;
    }
    for (uint32_t i = 0; i < g.ld32(e + 0x10); ++i)
        jal(rdram, ctx, runtime, 0x2A9C38u, {g.ld32(e + 0xC) + i * 0x60});
    jal(rdram, ctx, runtime, 0x2B4B40u, {g.ld32(e + 0xC)});
    const uint32_t hook = 0x730FC8u + 0x10C;
    if (g.ld32(e + 0x14) != 0)
        for (uint32_t field : {0x14u, 0x18u, 0x24u, 0x20u, 0x28u})
            jal(rdram, ctx, runtime, g.ld32(hook), {g.ld32(e + field)});
    jal(rdram, ctx, runtime, g.ld32(hook), {e});
    g.st32(fx + 0x40, 0);
    ret(ctx, 1);
}
