// 0x23A6B8 DestroyRasterIfAny(raster): 0x228388 RwRasterDestroy(raster) unless raster (the whole register) is NULL.
// Returns what that returns; with NULL, v0 is left as it was.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x23A6B8, DestroyRasterIfAny, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    if (reg64(ctx, 4) == 0)
        return retVoid(ctx);
    call(rdram, ctx, runtime, 0x228388u);
    ctx->pc = reg(ctx, 31);
}
