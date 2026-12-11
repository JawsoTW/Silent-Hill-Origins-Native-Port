// 0x28F030 ReleaseTexturedObject(obj): drops one reference (+0x74). While references are left returns 0; on the
// last one destroys its texture (+0x68, 0x22ADD0 RwTextureDestroy) when set, gives obj back to the free list at
// 0x7068B0 with RwFreeListFree and returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x28F030, ReleaseTexturedObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const int32_t refs = static_cast<int32_t>(g.ld32(obj + 0x74u) - 1u);
    g.st32(obj + 0x74u, static_cast<uint32_t>(refs));
    if (refs > 0)
        return ret(ctx, 0);
    const uint32_t texture = g.ld32(obj + 0x68u);
    setReg(ctx, 4, texture);
    if (texture != 0)
        call(rdram, ctx, runtime, 0x22ADD0u);
    const uint32_t freeListFree = g.ld32(rw_engine::kFreeListFree);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 2, freeListFree);
    setReg(ctx, 6, 0x700000u);
    call(rdram, ctx, runtime, freeListFree, {g.ld32(0x7068B0u), obj});
    ret(ctx, 1);
}
