// 0x1B9818 FreeBuffers_1B9818(self): clears +0x20, frees the buffer +0x264 when there is one (and clears it),
// destroys the raster +0x268 when self owns it (+0x280) and there is one (RwRasterDestroy), and clears +0x268.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B9818, FreeBuffers_1B9818, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint32_t self = arg(ctx, 0);
    setReg64(ctx, 16, reg64(ctx, 4));
    g.st32(self + 0x20u, 0u);
    const uint32_t buffer = g.ld32(self + 0x264u);
    setReg(ctx, 4, buffer);
    if (buffer != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(buffer)
        g.st32(self + 0x264u, 0u);
    }
    setReg(ctx, 2, g.ld32(self + 0x280u));
    if (g.ld32(self + 0x280u) != 0)
    {
        const uint32_t raster = g.ld32(self + 0x268u);
        setReg(ctx, 4, raster);
        if (raster != 0)
            call(rdram, ctx, runtime, 0x228388u, {}); // RwRasterDestroy(raster)
    }
    g.st32(self + 0x268u, 0u);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
