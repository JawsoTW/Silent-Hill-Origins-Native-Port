// 0x2AA9B8 IntersectRaySphere (out, center, dir, origin; f12 = radius): 1 when origin is inside the sphere (out = (0, 1) when given); with out:
// -1 when the ray points away (dot(origin - center, dir) <= 0), else out+4 = |dir|^2 and, when the discriminant b^2 - a*c
// allows (and b - a is not over 0 or the discriminant is not under (b - a)^2), out+0 = b - sqrt(disc) and 1; otherwise 0
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2AA9B8, IntersectRaySphere, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), center = arg(ctx, 1), dir = arg(ctx, 2), origin = arg(ctx, 3);
    const float dz = sub_s(g.ldf(origin + 8), g.ldf(center + 8));
    const float dx = sub_s(g.ldf(origin), g.ldf(center));
    const float dy = sub_s(g.ldf(origin + 4), g.ldf(center + 4));
    const float r2 = mul_s(ctx->f[12], ctx->f[12]);
    ctx->f[12] = r2;
    ctx->f[0] = add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), mul_s(dz, dz));
    const float c = sub_s(ctx->f[0], r2);
    const bool inside = lt_s(c, 0.0f);
    if (out == 0)
    {
        ret(ctx, inside ? 1 : 0);
        return;
    }
    if (inside)
    {
        ctx->f[0] = fbits(0x3F800000u);
        g.stf(out, 0.0f);
        g.stf(out + 4, ctx->f[0]);
        ret(ctx, 1);
        return;
    }
    const float ux = g.ldf(dir), uy = g.ldf(dir + 4), uz = g.ldf(dir + 8);
    ctx->f[0] = add_s(mul_s(dx, ux), mul_s(dy, uy));
    const float b = add_s(ctx->f[0], mul_s(dz, uz));
    if (le_s(b, 0.0f))
    {
        ret(ctx, -1);
        return;
    }
    const float a = add_s(add_s(mul_s(ux, ux), mul_s(uy, uy)), mul_s(uz, uz));
    const float disc = sub_s(mul_s(b, b), mul_s(a, c));
    ctx->f[0] = a;
    g.stf(out + 4, a);
    if (lt_s(disc, 0.0f))
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[0] = sub_s(b, a);
    if (lt_s(0.0f, ctx->f[0]))
    {
        ctx->f[0] = mul_s(ctx->f[0], ctx->f[0]);
        if (lt_s(disc, ctx->f[0]))
        {
            ret(ctx, 0);
            return;
        }
    }
    ctx->f[0] = sub_s(b, sqrt_s(disc));
    g.stf(out, ctx->f[0]);
    ret(ctx, 1);
}
