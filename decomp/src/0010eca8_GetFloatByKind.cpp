// 0x10ECA8 GetFloatByKind(obj, kind): f0 = obj+0x14 for kind 1, +0x18 for 0, +0x1C for 2, else 1.0 (kind is the whole
// register, signed). Returns 2 for kinds of 2 and up, else 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10ECA8, GetFloatByKind, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const int64_t k = static_cast<int64_t>(reg64(ctx, 5));
    if (k == 1)
    {
        ctx->f[0] = g.ldf(obj + 0x14);
        return ret(ctx, 1);
    }
    if (k >= 2)
    {
        ctx->f[0] = k == 2 ? g.ldf(obj + 0x1C) : 1.0f;
        return ret(ctx, 2);
    }
    ctx->f[0] = k == 0 ? g.ldf(obj + 0x18) : 1.0f;
    ret(ctx, 1);
}
