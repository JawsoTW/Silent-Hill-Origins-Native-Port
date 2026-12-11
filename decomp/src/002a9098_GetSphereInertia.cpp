// 0x2A9098 GetSphereInertia (obj, m, v): v.xyz = 0; m's off-diagonal words (+0xC, +0x10, +0x14) = 0, m->+0x18 = 1.0; with r =
// obj->+0x4C, the diagonal (+0, +4, +8) = r*r*b, f0 = r*r*a*r (a, b = the floats at gp-0x7F4C, gp-0x7F48); v0 left as is
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2A9098, GetSphereInertia, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), m = arg(ctx, 1), v = arg(ctx, 2);
    const uint32_t gp = reg(ctx, 28);
    g.stf(v + 0, 0.0f);
    g.stf(v + 8, 0.0f);
    g.stf(v + 4, 0.0f);
    g.stf(m + 0xC, 0.0f);
    g.stf(m + 0x14, 0.0f);
    g.stf(m + 0x18, 1.0f);
    g.stf(m + 0x10, 0.0f);
    const float r = g.ldf(obj + 0x4C);
    const float a = g.ldf(gp - 0x7F4C), b = g.ldf(gp - 0x7F48);
    const float diag = mul_s(r, mul_s(r, b));
    ctx->f[0] = mul_s(mul_s(r, mul_s(r, a)), r);
    g.stf(m + 8, diag);
    g.stf(m + 0, diag);
    g.stf(m + 4, diag);
    retVoid(ctx);
}
