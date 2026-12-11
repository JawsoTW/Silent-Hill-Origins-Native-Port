// 0x2577D0 RpLightDestroy(light) (RenderWare): runs the light plugins' destructors (0x24E5F8 with the light plugin
// registry 0x5C1228), releases its frame (0x22B618), and gives it back to the light free list (in the light module's
// globals, offset at 0x6B3FC0) with RwFreeListFree. Returns 1 (TRUE).
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2577D0, RpLightDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t light = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x24E5F8u, {0x5C1228u, light});
    call(rdram, ctx, runtime, 0x22B618u, {light});
    const uint32_t moduleGlobals = g.ld32(0x6B3FC0u) + rw_engine::kGlobals;
    const uint32_t freeListFree = g.ld32(rw_engine::kFreeListFree);
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg(ctx, 2, freeListFree);
    call(rdram, ctx, runtime, freeListFree, {g.ld32(moduleGlobals), light, moduleGlobals});
    ret(ctx, 1);
}
