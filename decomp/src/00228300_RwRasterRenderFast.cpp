// 0x228300 RwRasterRenderFast(raster, x, y) (RenderWare): the device's fast raster render (stdFunc
// rwSTANDARDRASTERRENDERFAST)(raster, &pos, 0) with pos = {x, y} on the stack (0x30-byte frame). Returns raster.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x228300, RwRasterRenderFast, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint64_t raster = reg64(ctx, 4);
    const uint32_t pos = stackFrame.at(0);
    g.st32(pos + 0, arg(ctx, 1));
    g.st32(pos + 4, arg(ctx, 2));
    const uint32_t render = g.ld32(rw_engine::stdFunc(rw_engine::kRasterRenderFast));
    setReg(ctx, 5, pos);
    setReg64(ctx, 6, 0);
    setReg(ctx, 2, render);
    call(rdram, ctx, runtime, render);
    setReg64(ctx, 2, raster);
    retVoid(ctx);
}
