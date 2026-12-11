// 0x1A24A8 InReach_1A24A8(obj, i, p, q): in states 2 and 3 (+0x1340) only while 0x1A4AE8(0x1A47B0()) < 2, otherwise
// 0; then 1 when the squared distance from p to q is above the square of reach i (floats at +0x12BC), else 0 (f0 =
// the squared distance).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// EE FPU rounds toward zero and has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A24A8, InReach_1A24A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), i = arg(ctx, 1), p = arg(ctx, 2), q = arg(ctx, 3);
    Frame f(ctx, 0x70);
    if (g.ld32(obj + 0x1340u) - 2u < 2u)
    {
        const uint32_t set = call(rdram, ctx, runtime, 0x1A47B0u, {});
        if (call(rdram, ctx, runtime, 0x1A4AE8u, {set}) >= 2u)
        {
            ret(ctx, 0);
            return;
        }
    }
    const float dz = FPU_SUB_S(g.ldf(q + 8u), g.ldf(p + 8u));
    const float dx = FPU_SUB_S(g.ldf(q), g.ldf(p));
    const float dy = FPU_SUB_S(g.ldf(q + 4u), g.ldf(p + 4u));
    const float d[3] = {dx, dy, dz};
    for (uint32_t k = 0; k < 3; ++k)
    {
        g.stf(f.at(0x10u + k * 4u), d[k]);
        g.stf(f.at(k * 4u), d[k]);
    }
    const float reach = g.ldf(obj + (i << 2) + 0x12BCu);
    setReg(ctx, 3, obj + (i << 2));
    ctx->f[0] = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(dx, dx), FPU_MUL_S(dy, dy)), FPU_MUL_S(dz, dz));
    ret(ctx, FPU_C_OLT_S(FPU_MUL_S(reach, reach), ctx->f[0]) ? 1u : 0u);
}
