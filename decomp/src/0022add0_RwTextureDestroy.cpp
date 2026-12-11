// 0x22ADD0 RwTextureDestroy(texture) (RenderWare): drops one reference (refCount at +0x54). While references are
// left returns TRUE (1); at the last one the texture really goes (0x22A820) and its result is returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22ADD0, RwTextureDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const Guest g{rdram, ctx, runtime};
    const uint32_t texture = arg(ctx, 0);
    const uint32_t refCount = g.ld32(texture + 0x54) - 1;
    g.st32(texture + 0x54, refCount);
    if (static_cast<int32_t>(refCount) > 0)
        return ret(ctx, 1);
    call(rdram, ctx, runtime, 0x22A820u);
    ctx->pc = reg(ctx, 31);
}
