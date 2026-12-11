// 0x1E0178 LerpColor(out, a, b, t in f12): the four floats at +8..+0x14: out = a + (b - a) * t, with the original's
// order of loads and stores (out may be a or b). f0 = a's last float.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1E0178, LerpColor, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const float t = ctx->f[12];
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
