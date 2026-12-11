// 0x1379A0 AddFloat1ABCUpTo1AC0(obj, f12): the float obj+0x1ABC += f12, at most obj+0x1AC0 (f0 = the sum before the
// limit).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1379A0, AddFloat1ABCUpTo1AC0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = FPU_ADD_S(g.ldf(obj + 0x1ABC), ctx->f[12]);
    ctx->f[1] = g.ldf(obj + 0x1AC0);
    g.stf(obj + 0x1ABC, ctx->f[0]);
    if (setCC(ctx, FPU_C_LT_S(ctx->f[1], ctx->f[0])))
        g.stf(obj + 0x1ABC, ctx->f[1]);
    retVoid(ctx);
}
