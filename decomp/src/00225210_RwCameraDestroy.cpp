// 0x225210 RwCameraDestroy(camera) (RenderWare): runs the camera plugins' destructors (0x24E5F8 with the camera
// plugin registry 0x5C02D0), releases its frame (0x22B618), and gives it back to the camera free list (in the camera
// module's globals, offset at 0x6B3E80) with RwFreeListFree. Returns 1 (TRUE).
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x225210, RwCameraDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t camera = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x24E5F8u, {0x5C02D0u, camera});
    call(rdram, ctx, runtime, 0x22B618u, {camera});
    const uint32_t moduleGlobals = g.ld32(0x6B3E80u) + rw_engine::kGlobals;
    const uint32_t freeListFree = g.ld32(rw_engine::kFreeListFree);
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg(ctx, 2, freeListFree);
    call(rdram, ctx, runtime, freeListFree, {g.ld32(moduleGlobals), camera, moduleGlobals});
    ret(ctx, 1);
}
