// 0x223630 DestroyTextureCallback223630(texture): a texture-dictionary walk callback: destroys the texture
// (0x22ADD0 RwTextureDestroy) and returns it, so that the walk goes on.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x223630, DestroyTextureCallback223630, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame frame(ctx, 0x20);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint64_t texture = reg64(ctx, 4);
    setReg64(ctx, 16, texture);
    call(rdram, ctx, runtime, 0x22ADD0u, {});
    setReg64(ctx, 2, texture);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x10)], 16);
    ctx->pc = reg(ctx, 31);
}
