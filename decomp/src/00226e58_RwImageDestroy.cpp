// 0x226E58 RwImageDestroy(image) (RenderWare): frees the pixels first when the image owns them (flags bit 0,
// 0x226FD8 RwImageFreePixels), runs the image plugins' destructors (0x24E5F8 with the image plugin registry
// 0x5C0418) and gives the image back to the image free list (module globals at offset 0x6B3E90) with
// RwFreeListFree. Returns 1 (TRUE).
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x226E58, RwImageDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t image = arg(ctx, 0);
    const uint32_t owned = g.ld32(image) & 1u;
    setReg(ctx, 2, owned);
    if (owned != 0)
        call(rdram, ctx, runtime, 0x226FD8u);
    call(rdram, ctx, runtime, 0x24E5F8u, {0x5C0418u, image});
    const uint32_t moduleGlobals = g.ld32(0x6B3E90u) + rw_engine::kGlobals;
    const uint32_t freeListFree = g.ld32(rw_engine::kFreeListFree);
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg(ctx, 2, freeListFree);
    call(rdram, ctx, runtime, freeListFree, {g.ld32(moduleGlobals), image, moduleGlobals});
    ret(ctx, 1);
}
