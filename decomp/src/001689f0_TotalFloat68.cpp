// 0x1689F0 TotalFloat68(): the sum of the float +0x68 of every node of the list at 0x3386AC (next at +0x4C), at most
// 1.0 (f0). Returns 0.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1689F0, TotalFloat68, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ctx->f[1] = 0.0f;
    for (uint32_t n = g.ld32(0x3386ACu); n != 0;)
    {
        ctx->f[0] = g.ldf(n + 0x68);
        n = g.ld32(n + 0x4C);
        ctx->f[1] = FPU_ADD_S(ctx->f[1], ctx->f[0]);
    }
    ctx->f[0] = 1.0f;
    if (setCC(ctx, FPU_C_LT_S(ctx->f[0], ctx->f[1])))
        ctx->f[1] = ctx->f[0];
    ctx->f[0] = ctx->f[1];
    ret(ctx, 0);
}
