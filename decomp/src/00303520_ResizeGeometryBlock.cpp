// 0x303520 ResizeGeometryBlock (blk, size): moves the block's data (+0x20) to a new size with the realloc hook at 0x7310D8 (flags 0x1040409) and moves
// every pointer into it by the distance: +8 and +0x20 (the data), +0x14 and +0x1C when set, and the six words at +8 .. +0x1C
// of each of the +4 0x28-byte entries when set; +0x24 = size; returns 1, or posts error 0x80000013 (0x24A120 / 0x24A068)
// and returns 0 when the realloc fails
#include "decomp_d.h"

PS2X_DECOMP(0x303520, ResizeGeometryBlock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x50);
    const uint32_t sp = reg(ctx, 29), blk = arg(ctx, 0), size = arg(ctx, 1);
    const uint32_t old = g.ld32(blk + 0x20);
    setReg(ctx, 4, old);
    setReg(ctx, 6, 0x1040409u);
    jal(rdram, ctx, runtime, g.ld32(0x7310D8u));
    const uint32_t data = reg(ctx, 2);
    if (reg64(ctx, 2) == 0)
    {
        g.st32(sp, 1);
        g.st32(sp + 4, jal(rdram, ctx, runtime, 0x24A120u, {0x80000013u, size}));
        jal(rdram, ctx, runtime, 0x24A068u, {sp});
        ret(ctx, 0);
        return;
    }
    const uint32_t delta = data - old;
    const uint32_t p14 = g.ld32(blk + 0x14);
    g.st32(blk + 0x24, size);
    g.st32(blk + 8, data);
    const uint32_t count = g.ld32(blk + 4);
    g.st32(blk + 0x20, data);
    if (p14 != 0)
        g.st32(blk + 0x14, p14 + delta);
    if (g.ld32(blk + 0x1C) != 0)
        g.st32(blk + 0x1C, g.ld32(blk + 0x1C) + delta);
    for (uint32_t i = 0; i < count; i++)
        for (uint32_t o = 8; o <= 0x1C; o += 4)
        {
            const uint32_t at = g.ld32(blk + 8) + i * 0x28 + o;
            if (g.ld32(at) != 0)
                g.st32(at, g.ld32(at) + delta);
        }
    ret(ctx, 1);
}
