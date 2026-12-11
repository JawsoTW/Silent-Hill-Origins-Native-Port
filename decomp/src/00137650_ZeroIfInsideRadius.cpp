// 0x137650 ZeroIfInsideRadius(_, px, py): *px = *py = 0 when (*px)^2 + (*py)^2 < r^2, r = the float at 0x33836C (f0 =
// r^2).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x137650, ZeroIfInsideRadius, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t px = arg(ctx, 1), py = arg(ctx, 2);
    ctx->f[2] = g.ldf(px);
    ctx->f[1] = g.ldf(py);
    ctx->f[2] = FPU_MUL_S(ctx->f[2], ctx->f[2]);
    ctx->f[0] = g.ldf(0x33836Cu);
    ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[1]);
    ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[0]);
    ctx->f[2] = FPU_ADD_S(ctx->f[2], ctx->f[1]);
    if (setCC(ctx, FPU_C_LT_S(ctx->f[2], ctx->f[0])))
    {
        g.st32(px, 0);
        g.st32(py, 0);
    }
    ret(ctx, 0x340000u);
}
