// 0x2285B8 RwRasterShowRaster(raster, device, flags) (RenderWare): 0x24CE00(raster, device, flags) first, then the
// device's show-raster (stdFunc rwSTANDARDRASTERSHOWRASTER, read before that call)(raster, device, flags). Returns
// raster when that worked, else NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2285B8, RwRasterShowRaster, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint64_t raster = reg64(ctx, 4), device = reg64(ctx, 5), flags = reg64(ctx, 6);
    const uint32_t showRaster = g.ld32(rw_engine::stdFunc(rw_engine::kRasterShowRaster));
    setReg(ctx, 2, 0x730000u);
    call(rdram, ctx, runtime, 0x24CE00u);
    setReg64(ctx, 4, raster);
    setReg64(ctx, 5, device);
    setReg64(ctx, 6, flags);
    call(rdram, ctx, runtime, showRaster);
    setReg64(ctx, 2, reg64(ctx, 2) == 0 ? 0 : raster);
    ctx->pc = reg(ctx, 31);
}
