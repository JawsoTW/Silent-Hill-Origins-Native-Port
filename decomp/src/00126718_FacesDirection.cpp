// 0x126718 FacesDirection(obj, v): 1 if the dot product of the 3 floats at v and those at +0x30 of obj->+0x40 is 0 or
// more, else 0 (f0 = the dot product).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x126718, FacesDirection, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = g.ld32(arg(ctx, 0) + 0x40), v = arg(ctx, 1);
    ctx->f[0] = g.ldf(v);
    ctx->f[3] = g.ldf(m + 0x30);
    ctx->f[4] = g.ldf(m + 0x34);
    ctx->f[2] = g.ldf(v + 4);
    ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[3]);
    ctx->f[1] = g.ldf(v + 8);
    ctx->f[2] = FPU_MUL_S(ctx->f[2], ctx->f[4]);
    ctx->f[3] = g.ldf(m + 0x38);
    ctx->f[4] = 0.0f;
    ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[3]);
    ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[2]);
    ctx->f[0] = FPU_ADD_S(ctx->f[0], ctx->f[1]);
    ret(ctx, setCC(ctx, FPU_C_LE_S(ctx->f[4], ctx->f[0])) ? 1 : 0);
}
