// 0x1E0090 LerpKeysAt(out, a, b, x in f12): t = (x - a+4) / |b+4 - a+4|, or 0 when that gap is under 0.02; then the
// four floats at +8..+0x14: out = a + (b - a) * t, with the original's order of loads and stores (as LerpColor
// 0x1E0178). f0 = a's last float, f12 = t.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1E0090, LerpKeysAt, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const float x = ctx->f[12];
    const float a4 = g.ldf(a + 4u);
    float gap = sub_s(g.ldf(b + 4u), a4);
    if (lt_s(gap, 0.0f))
        gap = neg_s(gap);
    float t = 0.0f;
    if (!lt_s(gap, fbits(0x3CA3D70Au)))
        t = div_s(sub_s(x, a4), gap);
    ctx->f[12] = t;
    float d0 = sub_s(g.ldf(b + 8u), g.ldf(a + 8u));
    g.stf(out + 8u, d0);
    float d1 = sub_s(g.ldf(b + 0xCu), g.ldf(a + 0xCu));
    g.stf(out + 0xCu, d1);
    float d2 = sub_s(g.ldf(b + 0x10u), g.ldf(a + 0x10u));
    g.stf(out + 0x10u, d2);
    float d3 = sub_s(g.ldf(b + 0x14u), g.ldf(a + 0x14u));
    d0 = mul_s(d0, t);
    d3 = mul_s(d3, t);
    g.stf(out + 8u, d0);
    d1 = mul_s(d1, t);
    d2 = mul_s(d2, t);
    g.stf(out + 0x14u, d3);
    g.stf(out + 0xCu, d1);
    g.stf(out + 0x10u, d2);
    g.stf(out + 8u, add_s(d0, g.ldf(a + 8u)));
    g.stf(out + 0xCu, add_s(d1, g.ldf(a + 0xCu)));
    g.stf(out + 0x10u, add_s(d2, g.ldf(a + 0x10u)));
    const float last = g.ldf(a + 0x14u);
    ctx->f[0] = last;
    g.stf(out + 0x14u, add_s(d3, last));
    retVoid(ctx);
}
