// 0x1086E0 Ratio28Over40(obj): the float obj+0x28 / obj+0x40 (f0; returns obj+0x18) when obj+0x1C and +0x18 are set,
// else 0.0 (returns 0).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1086E0, Ratio28Over40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x1C) == 0)
    {
        ctx->f[0] = 0.0f;
        return ret(ctx, 0);
    }
    const uint32_t v = g.ld32(obj + 0x18);
    if (v == 0)
    {
        ctx->f[0] = 0.0f;
        return ret(ctx, 0);
    }
    ctx->f[1] = g.ldf(obj + 0x40);
    ctx->f[0] = g.ldf(obj + 0x28);
    if (ctx->f[1] == 0.0f)
        ctx->fcr31 |= 0x100000; // divide-by-zero flag, as the EE sets it
    ctx->f[0] = FPU_DIV_S(ctx->f[0], ctx->f[1]);
    ret(ctx, v);
}
