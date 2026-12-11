// 0x22BB08 DiffAndProjectError(out, a, b): out = a - b (6 floats). Then, when out[0] > 0 and b[0] > 0, out[5] -=
// the squared distance between b[1..4] / b[0] and out[1..4] / out[0], divided by 1/b[0] + 1/out[0]. f0 as the
// original leaves it.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x22BB08, DiffAndProjectError, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    float d[6];
    for (uint32_t i = 0; i < 6; ++i)
    {
        const float bi = g.ldf(b + i * 4);
        d[i] = sub_s(g.ldf(a + i * 4), bi);
        g.stf(out + i * 4, d[i]);
        ctx->f[0] = bi;
    }
    if (!lt_s(0.0f, d[0]))
        return retVoid(ctx);
    const float b0 = g.ldf(b);
    ctx->f[0] = b0;
    if (!lt_s(0.0f, b0))
        return retVoid(ctx);
    const float kd = div_s(1.0f, d[0]), kb = div_s(1.0f, b0);
    float sum = 0.0f;
    for (uint32_t i = 1; i < 5; ++i)
    {
        const float e = sub_s(mul_s(g.ldf(b + i * 4), kb), mul_s(d[i], kd));
        sum = i == 1 ? mul_s(e, e) : add_s(sum, mul_s(e, e));
    }
    const float r = sub_s(d[5], div_s(sum, add_s(kb, kd)));
    g.stf(out + 0x14, r);
    ctx->f[0] = r;
    retVoid(ctx);
}
