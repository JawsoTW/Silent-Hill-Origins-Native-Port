// 0x228388 RwRasterDestroy(raster) (RenderWare): runs the raster plugins' destructors (0x24E5F8 with the raster
// plugin registry 0x5C0430), lets the device free it (stdFunc rwSTANDARDRASTERDESTROY(NULL, raster, 0)) and gives it
// back to the raster free list (raster module globals at offset 0x6B3E98, list at +0x60) with RwFreeListFree.
// Returns 1 (TRUE).
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x228388, RwRasterDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t raster = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x24E5F8u, {0x5C0430u, raster});
    const uint32_t destroy = g.ld32(rw_engine::stdFunc(rw_engine::kRasterDestroy));
    setReg(ctx, 2, destroy);
    call(rdram, ctx, runtime, destroy, {0, raster, 0});
    const uint32_t module = g.ld32(0x6B3E98u) + rw_engine::kGlobals;
    const uint32_t freeListFree = g.ld32(rw_engine::kFreeListFree);
    setReg(ctx, 3, module);
    setReg(ctx, 2, freeListFree);
    call(rdram, ctx, runtime, freeListFree, {g.ld32(module + 0x60u), raster});
    ret(ctx, 1);
}
