// 0x137508 Progress150C(obj): with obj+0x1528 set and the float +0x152C not the float at 0x68E42C: (+0x152C -
// +0x150C) / (0 - +0x150C) + 0 (f0), else 0.0. Returns 0x690000 (left in v0).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x137508, Progress150C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[3] = 0.0f;
    if (g.ld32(obj + 0x1528) != 0)
    {
        ctx->f[2] = g.ldf(obj + 0x152C);
        ctx->f[0] = g.ldf(0x68E42Cu);
        if (!setCC(ctx, FPU_C_EQ_S(ctx->f[2], ctx->f[0])))
        {
            ctx->f[0] = g.ldf(obj + 0x150C);
            ctx->f[1] = FPU_SUB_S(ctx->f[3], ctx->f[0]);
            ctx->f[0] = FPU_SUB_S(ctx->f[2], ctx->f[0]);
            if (ctx->f[1] == 0.0f)
                ctx->fcr31 |= 0x100000; // divide-by-zero flag, as the EE sets it
            ctx->f[0] = FPU_DIV_S(ctx->f[0], ctx->f[1]);
            ctx->f[3] = FPU_ADD_S(ctx->f[0], ctx->f[3]);
        }
    }
    ctx->f[0] = ctx->f[3];
    ret(ctx, 0x690000u);
}
