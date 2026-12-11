// 0x23B508 DestroyTwoRasters(): destroys the rasters kept at 0x6B3F38 and 0x6B3F3C (0x228388 RwRasterDestroy), each
// only if set, clearing its word after. v0 as the last callee leaves it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x23B508, DestroyTwoRasters, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    for (const uint32_t slot : {0x6B3F38u, 0x6B3F3Cu})
    {
        const uint32_t raster = g.ld32(slot);
        setReg(ctx, 4, raster);
        if (raster == 0)
            continue;
        call(rdram, ctx, runtime, 0x228388u);
        setReg(ctx, 1, 0x6B0000u);
        g.st32(slot, 0);
    }
    ctx->pc = reg(ctx, 31);
}
