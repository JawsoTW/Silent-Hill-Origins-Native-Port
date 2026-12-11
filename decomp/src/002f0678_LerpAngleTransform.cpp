// 0x2F0678 LerpAngleTransform (out, a, b; f12 = t): out = a + t * (b - a) for the five values of the angle-form transform at +8, the angle
// (first) taking the short way round (the difference is wrapped by the constants at gp-0x7CF4 .. gp-0x7CE8)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2F0678, LerpAngleTransform, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0) + 8, a = arg(ctx, 1) + 8, b = arg(ctx, 2) + 8;
    const float t = ctx->f[12];
    float d = sub_s(g.ldf(b), g.ldf(a));
    if (lt_s(d, g.ldf(0x6BB070u - 0x7CF4u)))
        d = add_s(d, g.ldf(0x6BB070u - 0x7CF0u)); // the angle goes the short way round
    else if (lt_s(g.ldf(0x6BB070u - 0x7CECu), d))
        d = sub_s(d, g.ldf(0x6BB070u - 0x7CE8u));
    g.stf(out, add_s(g.ldf(a), mul_s(t, d)));
    for (uint32_t k = 1; k < 6; k++)
    {
        const float from = g.ldf(a + k * 4);
        ctx->f[0] = mul_s(t, sub_s(g.ldf(b + k * 4), from));
        g.stf(out + k * 4, add_s(from, ctx->f[0]));
    }
    ret(ctx, a);
}
