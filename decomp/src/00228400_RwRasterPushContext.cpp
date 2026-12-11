// 0x228400 RwRasterPushContext(raster) (RenderWare): makes raster the device's raster context (stdFunc
// rwSTANDARDSETRASTERCONTEXT(NULL, raster, 0)); if that failed returns NULL. Otherwise pushes it on the raster
// module's context stack (module offset at gp-0x71D8; depth +0x28 goes up by one, entry depth at +4*depth) and
// returns raster (the whole register).
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x228400, RwRasterPushContext, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint64_t raster = reg64(ctx, 4);
    const uint32_t setContext = g.ld32(rw_engine::stdFunc(rw_engine::kSetRasterContext));
    setReg(ctx, 2, setContext);
    setReg64(ctx, 5, raster);
    setReg64(ctx, 6, 0);
    call(rdram, ctx, runtime, setContext, {0});
    const bool ok = reg64(ctx, 2) != 0;
    const uint32_t moduleOffset = g.ld32(reg(ctx, 28) - 0x71D8u);
    setReg(ctx, 3, moduleOffset);
    if (!ok)
        return ret(ctx, 0);
    const uint32_t module = moduleOffset + rw_engine::kGlobals;
    const uint32_t depth = g.ld32(module + 0x28u) + 1u;
    g.st32(module + 0x28u, depth);
    g.st32(module + depth * 4u, static_cast<uint32_t>(raster));
    setReg64(ctx, 2, raster);
    ctx->pc = reg(ctx, 31);
}
