// 0x22B9B8 SumAndProjectError(out, a, b): out[5] = a[5] + b[5], plus (when a[0] > 0 and b[0] > 0) the squared
// distance between a[1..4] / a[0] and b[1..4] / b[0], divided by 1/a[0] + 1/b[0]; then out[1..4] and out[0] = a + b.
// f0 = out[0]. The counterpart of 0x22BB08.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x22B9B8, SumAndProjectError, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const float s5 = add_s(g.ldf(a + 0x14), g.ldf(b + 0x14));
    g.stf(out + 0x14, s5);
    const float a0 = g.ldf(a);
    if (lt_s(0.0f, a0))
    {
        const float b0 = g.ldf(b);
        if (lt_s(0.0f, b0))
        {
            const float kb = div_s(1.0f, b0), ka = div_s(1.0f, a0);
            float sum = 0.0f;
            for (uint32_t i = 1; i < 5; ++i)
            {
                const float e = sub_s(mul_s(g.ldf(a + i * 4), ka), mul_s(g.ldf(b + i * 4), kb));
                sum = i == 1 ? mul_s(e, e) : add_s(sum, mul_s(e, e));
            }
            g.stf(out + 0x14, add_s(s5, div_s(sum, add_s(ka, kb))));
        }
    }
    for (uint32_t i = 1; i < 5; ++i)
        g.stf(out + i * 4, add_s(g.ldf(a + i * 4), g.ldf(b + i * 4)));
    const float s0 = add_s(g.ldf(a), g.ldf(b));
    g.stf(out, s0);
    ctx->f[0] = s0;
    retVoid(ctx);
}
