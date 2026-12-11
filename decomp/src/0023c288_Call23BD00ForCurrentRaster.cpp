// 0x23C288 Call23BD00ForCurrentRaster(): 0 when there is no raster at 0x6B3F30; else 0x23BD00(0, a rect on the stack
// {0, 0, the raster's +0xC, its +0x10}).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x23C288, Call23BD00ForCurrentRaster, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t raster = g.ld32(0x6B3F30u);
    setReg(ctx, 3, raster);
    if (raster == 0)
        return ret(ctx, 0);
    const uint32_t rect = stackFrame.at(0);
    g.st32(rect + 4u, 0);
    g.st32(rect, 0);
    const uint32_t w = g.ld32(raster + 0xCu);
    g.st32(rect + 8u, w);
    const uint32_t h = g.ld32(raster + 0x10u);
    g.st32(rect + 0xCu, h);
    setReg(ctx, 2, w);
    setReg(ctx, 3, h);
    call(rdram, ctx, runtime, 0x23BD00u, {0, rect});
    ctx->pc = reg(ctx, 31);
}
