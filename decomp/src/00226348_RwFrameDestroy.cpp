// 0x226348 RwFrameDestroy(frame) (RenderWare): takes the frame out of everything (0x2262B0), then gives it back to
// the frame free list (RwEngineInstance + the offset at 0x6B3E88: the frame module's globals, its free list first)
// with memoryFuncs' free-list free (freeList, frame). Returns TRUE (1).
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x226348, RwFrameDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t frame = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x2262B0u);
    const uint32_t moduleGlobals = g.ld32(0x6B3E88u) + rw_engine::kGlobals;
    const uint32_t freeListFree = g.ld32(rw_engine::kFreeListFree);
    setReg64(ctx, 5, frame);
    setReg(ctx, 6, moduleGlobals);
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg(ctx, 4, g.ld32(moduleGlobals));
    setReg(ctx, 2, freeListFree);
    call(rdram, ctx, runtime, freeListFree);
    ret(ctx, 1);
}
