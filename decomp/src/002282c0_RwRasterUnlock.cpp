// 0x2282C0 RwRasterUnlock(raster) (RenderWare): the device's raster unlock (stdFunc rwSTANDARDRASTERUNLOCK)(NULL,
// raster, 0). Returns raster (whole register).
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2282C0, RwRasterUnlock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t raster = reg64(ctx, 4);
    const uint32_t unlock = g.ld32(rw_engine::stdFunc(rw_engine::kRasterUnlock));
    setReg64(ctx, 6, 0);
    setReg64(ctx, 5, raster);
    setReg64(ctx, 4, 0);
    setReg(ctx, 2, unlock);
    call(rdram, ctx, runtime, unlock);
    setReg64(ctx, 2, raster);
    retVoid(ctx);
}
