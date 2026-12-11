// 0x2D9658 ReleaseModelDataB (d): drops one reference (+0); at 0 it frees its d->+4 0x4C-byte meshes at +0x14 (0x2B2D68 each), the +0x10 array
// (0x2B4B40), the buffers +0x14, +0x18, +0x1C, +0x28, +0x24 with the free hook at 0x7310D4, +0xC with 0x2B4A18 and +0x2C
// (when set) with the hook; returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2D9658, ReleaseModelDataB, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t d = arg(ctx, 0);
    const uint32_t refs = g.ld32(d) - 1;
    g.st32(d, refs);
    if (refs != 0)
    {
        ret(ctx, 1);
        return;
    }
    for (uint32_t i = 0; i < g.ld16(d + 4); ++i)
        jal(rdram, ctx, runtime, 0x2B2D68u, {g.ld32(d + 0x14) + i * 0x4C});
    jal(rdram, ctx, runtime, 0x2B4B40u, {g.ld32(d + 0x10)});
    const uint32_t hook = 0x730FC8u + 0x10C;
    for (uint32_t field : {0x14u, 0x18u, 0x1Cu, 0x28u, 0x24u})
        jal(rdram, ctx, runtime, g.ld32(hook), {g.ld32(d + field)});
    jal(rdram, ctx, runtime, 0x2B4A18u, {g.ld32(d + 0xC)});
    const uint32_t extra = g.ld32(d + 0x2C);
    if (extra != 0)
        jal(rdram, ctx, runtime, g.ld32(hook), {extra});
    ret(ctx, 1);
}
