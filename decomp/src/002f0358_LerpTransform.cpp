// 0x2F0358 LerpTransform (out, a, b; f12 = t): out = a + t * (b - a) for all six values
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2F0358, LerpTransform, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0) + 8, a = arg(ctx, 1) + 8, b = arg(ctx, 2) + 8;
    const float t = ctx->f[12];
    for (uint32_t k = 0; k < 6; k++)
    {
        const float from = g.ldf(a + k * 4), to = g.ldf(b + k * 4);
        const float d = sub_s(to, from);
        g.stf(out + k * 4, add_s(from, mul_s(t, d)));
        ctx->f[0] = d;
    }
    ctx->f[12] = mul_s(t, ctx->f[0]);
    ret(ctx, a);
}
