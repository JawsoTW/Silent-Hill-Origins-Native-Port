// 0x2F03F8 LerpTransformKeys (out, ka, kb; f12 = time): blends two keys (time at +4, transform at +8) at the given time:
// t = (time - ka.time) / (kb.time - ka.time), out = a + t * (b - a)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2F03F8, LerpTransformKeys, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ka = arg(ctx, 1), kb = arg(ctx, 2);
    const uint32_t out = arg(ctx, 0) + 8, a = ka + 8, b = kb + 8;
    const float t0 = g.ldf(ka + 4);
    const float t = div_s(sub_s(ctx->f[12], t0), sub_s(g.ldf(kb + 4), t0));
    for (uint32_t k = 0; k < 6; k++)
    {
        const float from = g.ldf(a + k * 4), to = g.ldf(b + k * 4);
        const float d = sub_s(to, from);
        g.stf(out + k * 4, add_s(from, mul_s(t, d)));
        ctx->f[0] = d;
    }
    ctx->f[12] = mul_s(t, ctx->f[0]);
    ret(ctx, b);
}
