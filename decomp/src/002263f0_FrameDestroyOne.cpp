// 0x2263F0 FrameDestroyOne(frame) (RenderWare frame module, static): one frame of RwFrameDestroyHierarchy: 0x226398
// (plugin data and dirty-list link go), then back to the frame free list as in 0x226348 RwFrameDestroy. Returns what
// the free-list free returns.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2263F0, FrameDestroyOne, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t frame = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x226398u);
    const uint32_t moduleGlobals = g.ld32(0x6B3E88u) + rw_engine::kGlobals;
    const uint32_t freeListFree = g.ld32(rw_engine::kFreeListFree);
    setReg64(ctx, 5, frame);
    setReg(ctx, 6, moduleGlobals);
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg(ctx, 4, g.ld32(moduleGlobals));
    setReg(ctx, 2, freeListFree);
    call(rdram, ctx, runtime, freeListFree);
    ctx->pc = reg(ctx, 31);
}
