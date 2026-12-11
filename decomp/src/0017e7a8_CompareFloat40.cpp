// 0x17E7A8 CompareFloat40(obj): t = float obj->+0x38 of the table at 0x6BF9A0. 1 if +0x40 < t (obj+0x3C set) or t <
// +0x40 (+0x3C clear), else 0 (f0 = +0x40).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x17E7A8, CompareFloat40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t dir = g.ld32(obj + 0x3C);
    ctx->f[1] = g.ldf((g.ld32(obj + 0x38) << 2) + 0x6BF9A0u);
    ctx->f[0] = g.ldf(obj + 0x40);
    const bool c = dir != 0 ? FPU_C_LT_S(ctx->f[0], ctx->f[1]) : FPU_C_LT_S(ctx->f[1], ctx->f[0]);
    ret(ctx, setCC(ctx, c) ? 1 : 0);
}
