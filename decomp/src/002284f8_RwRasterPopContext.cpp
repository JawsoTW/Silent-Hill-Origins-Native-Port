// 0x2284F8 RwRasterPopContext() (RenderWare): the raster module (globals at offset 0x6B3E98) keeps a stack of
// context rasters (depth at +0x28, entry i at +4*i). Pops one: depth -= 1, sets the device's raster context back
// to the entry below (stdFunc rwSTANDARDSETRASTERCONTEXT(NULL, that raster, 0)), and returns the popped raster when
// that worked, else NULL.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2284F8, RwRasterPopContext, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t module = g.ld32(0x6B3E98u) + rw_engine::kGlobals;
    const uint32_t depth = g.ld32(module + 0x28u);
    g.st32(module + 0x28u, depth - 1u);
    const uint32_t below = module + (depth - 1u) * 4u, top = module + depth * 4u;
    const uint32_t setContext = g.ld32(rw_engine::stdFunc(rw_engine::kSetRasterContext));
    const uint32_t popped = g.ld32(top);
    setReg(ctx, 8, rw_engine::kGlobals);
    setReg(ctx, 3, top);
    setReg(ctx, 2, setContext);
    call(rdram, ctx, runtime, setContext, {0, g.ld32(below), 0, below});
    ret(ctx, reg64(ctx, 2) != 0 ? popped : 0);
}
