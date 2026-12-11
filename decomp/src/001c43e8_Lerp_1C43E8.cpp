// 0x1C43E8 Lerp_1C43E8(obj, t f12): *(+0x2E4) = a + t * (b - a) with a = +0x2EC and b = +0x2F0 (f0 = b - a).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1C43E8, Lerp_1C43E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float a = g.ldf(obj + 0x2ECu), b = g.ldf(obj + 0x2F0u);
    const uint32_t out = g.ld32(obj + 0x2E4u);
    setReg(ctx, 2, out);
    ctx->f[0] = FPU_SUB_S(b, a);
    ctx->f[12] = FPU_MUL_S(ctx->f[12], ctx->f[0]);
    ctx->f[1] = FPU_ADD_S(a, ctx->f[12]);
    g.stf(out, ctx->f[1]);
    retVoid(ctx);
}
