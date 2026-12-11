// 0x2A8BD0 ComputeSwingTerms (obj, a, b): from r = obj->+0x4C, base = obj->+0x40 and the constants K1-K3 at gp-0x7F58 / -0x7F54 /
// -0x7F50: t = 2 * (base + r * K1); a = {r*r/4 + t*K2*t, the same, r*r/2, 0, 0, 0, 1}; b = {0, 0, 0}; returns r * (r * K3) * t
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2A8BD0, ComputeSwingTerms, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    const float r = g.ldf(obj + 0x4C), base = g.ldf(obj + 0x40);
    const float k1 = g.ldf(0x6BB070u - 0x7F58u), k2 = g.ldf(0x6BB070u - 0x7F54u);
    float t = add_s(base, mul_s(r, k1));
    const float quarter = mul_s(r, mul_s(r, 0.25f));
    t = add_s(t, t);
    const float half = mul_s(r, mul_s(r, 0.5f));
    const float x = add_s(quarter, mul_s(t, mul_s(t, k2)));
    g.stf(a + 8, half);
    g.stf(a + 4, x);
    g.stf(a + 0, x);
    g.st32(a + 0xC, 0);
    g.st32(a + 0x10, 0);
    g.stf(a + 0x18, 1.0f);
    g.st32(a + 0x14, 0);
    const float zero = g.ldf(a + 0xC);
    const float k3 = g.ldf(0x6BB070u - 0x7F50u);
    g.stf(b + 0, zero);
    g.stf(b + 8, zero);
    g.stf(b + 4, zero);
    ctx->f[0] = mul_s(mul_s(r, mul_s(r, k3)), t);
    retVoid(ctx);
}
