// 0x2F0758 LerpAngleTransformKeys (out, ka, kb; f12 = time): blends two angle-form keys (time at +4) at the given time as LerpAngleTransform
// does (wrap constants at gp-0x7CE4 .. gp-0x7CD8)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2F0758, LerpAngleTransformKeys, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ka = arg(ctx, 1), kb = arg(ctx, 2);
    const uint32_t out = arg(ctx, 0) + 8, a = ka + 8, b = kb + 8;
    const float t0 = g.ldf(ka + 4);
    const float t = div_s(sub_s(ctx->f[12], t0), sub_s(g.ldf(kb + 4), t0));
    ctx->f[12] = t;
    float d = sub_s(g.ldf(b), g.ldf(a));
    if (lt_s(d, g.ldf(0x6BB070u - 0x7CE4u)))
        d = add_s(d, g.ldf(0x6BB070u - 0x7CE0u)); // the angle goes the short way round
    else if (lt_s(g.ldf(0x6BB070u - 0x7CDCu), d))
        d = sub_s(d, g.ldf(0x6BB070u - 0x7CD8u));
    g.stf(out, add_s(g.ldf(a), mul_s(t, d)));
    for (uint32_t k = 1; k < 6; k++)
    {
        const float from = g.ldf(a + k * 4);
        ctx->f[0] = mul_s(t, sub_s(g.ldf(b + k * 4), from));
        g.stf(out + k * 4, add_s(from, ctx->f[0]));
    }
    ret(ctx, a);
}
