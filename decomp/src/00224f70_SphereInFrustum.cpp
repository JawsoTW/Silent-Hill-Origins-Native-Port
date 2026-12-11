// 0x224F70 SphereInFrustum(view, sphere): tests the sphere (x, y, z, r) against the 6 planes (20 bytes each) at
// view+0x94. Outside any plane: counts gp-0x7C5C, returns 0. Else, when plane 1's distance is below -1 and
// r / -distance is below the float at gp-0x7C64 (too small on screen): counts gp-0x7C58, returns 0. Else counts
// gp-0x7C60 and returns 2 (inside all) or 1 (crossing a plane). f0 as the original leaves it.
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x224F70, SphereInFrustum, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28), sphere = arg(ctx, 1);
    const float x = g.ldf(sphere), y = g.ldf(sphere + 4), z = g.ldf(sphere + 8), r = g.ldf(sphere + 0xC);
    uint32_t plane = arg(ctx, 0) + 0x94, result = 2;
    float d1 = 0.0f;
    for (int i = 0; i < 6; ++i, plane += 0x14)
    {
        const float zp = mul_s(z, g.ldf(plane + 8));
        const float d = sub_s(add_s(add_s(mul_s(x, g.ldf(plane)), mul_s(y, g.ldf(plane + 4))), zp), g.ldf(plane + 0xC));
        if (lt_s(r, d))
        {
            ctx->f[0] = zp;
            g.st32(gp - 0x7C5Cu, g.ld32(gp - 0x7C5Cu) + 1);
            return ret(ctx, 0);
        }
        if (lt_s(neg_s(r), d))
            result = 1;
        if (i == 1)
            d1 = d;
    }
    const float minSize = g.ldf(gp - 0x7C64u);
    ctx->f[0] = fbits(0xBF800000u); // -1
    if (lt_s(d1, fbits(0xBF800000u)))
    {
        ctx->f[0] = neg_s(d1);
        if (lt_s(div_s(g.ldf(sphere + 0xC), neg_s(d1)), minSize))
        {
            g.st32(gp - 0x7C58u, g.ld32(gp - 0x7C58u) + 1);
            return ret(ctx, 0);
        }
    }
    g.st32(gp - 0x7C60u, g.ld32(gp - 0x7C60u) + 1);
    ret(ctx, result);
}
