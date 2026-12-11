// 0x23A6D8 CloseImageRasters(): if the module is open (0x6B3F20 set), destroys the rasters at gp-0x7B64 and
// gp-0x7B68 (0x23A6B8 DestroyRasterIfAny), each only if set, clearing its word after. Returns the 0x6B3F20 word.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x23A6D8, CloseImageRasters, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t open = g.ld32(0x6B3F20u);
    if (open != 0)
    {
        for (const uint32_t offset : {0x7B64u, 0x7B68u})
        {
            const uint32_t raster = g.ld32(reg(ctx, 28) - offset);
            setReg(ctx, 4, raster);
            if (raster == 0)
                continue;
            call(rdram, ctx, runtime, 0x23A6B8u);
            g.st32(reg(ctx, 28) - offset, 0);
        }
    }
    ret(ctx, open);
}
