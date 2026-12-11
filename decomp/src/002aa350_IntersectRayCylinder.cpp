// 0x2AA350 IntersectRayCylinder (out, base, dir, origin, axis (t0), fromInside (t1), anyway (t2), radius f12): the ray origin + t * dir against the
// infinite cylinder of that radius round the unit axis through base. Without out: 1 when the origin is inside. Inside (and
// not anyway): out = (0, 1), 1. Otherwise with b = the ray's closing speed and a its squared speed across the axis: out +4 = a;
// -1 when moving away (not fromInside); 0 when it misses or the hit is out of reach; else out +0 = b -/+ sqrt(b^2 - a * c)
// (c = the origin's squared distance outside the radius) and 1
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2AA350, IntersectRayCylinder, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), base = arg(ctx, 1), dir = arg(ctx, 2), origin = arg(ctx, 3), axis = arg(ctx, 4);
    const bool fromInside = reg64(ctx, 9) != 0, anyway = reg64(ctx, 10) != 0;
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    const float radius = ctx->f[12];
    const float wx = sub_s(ld(origin), ld(base)), wy = sub_s(ld(origin + 4), ld(base + 4)), wz = sub_s(ld(origin + 8), ld(base + 8));
    const float ax = ld(axis), ay = ld(axis + 4), az = ld(axis + 8);
    const float along = add_s(add_s(mul_s(wx, ax), mul_s(wy, ay)), mul_s(wz, az));
    const float ww = add_s(add_s(mul_s(wx, wx), mul_s(wy, wy)), mul_s(wz, wz));
    ctx->f[0] = mul_s(along, along);
    const float c = sub_s(sub_s(ww, ctx->f[0]), mul_s(radius, radius)); // squared distance outside the radius
    const bool inside = lt_s(c, 0.0f);
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, inside ? 1 : 0);
        return;
    }
    if (inside && !anyway)
    {
        st(out, 0.0f);
        ctx->f[0] = 1.0f;
        st(out + 4, 1.0f);
        ret(ctx, 1);
        return;
    }
    const float dx = ld(dir), dy = ld(dir + 4), dz = ld(dir + 8);
    const float dAlong = add_s(add_s(mul_s(dx, ld(axis)), mul_s(dy, ld(axis + 4))), mul_s(dz, ld(axis + 8)));
    const float wd = add_s(add_s(mul_s(wx, dx), mul_s(wy, dy)), mul_s(wz, dz));
    const float b = sub_s(wd, mul_s(dAlong, along));
    if (!fromInside && le_s(b, 0.0f))
    {
        ctx->f[0] = 0.0f;
        ret(ctx, 0xFFFFFFFFu); // moving away
        return;
    }
    const float a = sub_s(add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), mul_s(dz, dz)), mul_s(dAlong, dAlong));
    const float disc = sub_s(mul_s(b, b), mul_s(a, c));
    st(out + 4, a);
    ctx->f[0] = a;
    if (lt_s(disc, 0.0f))
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[0] = sub_s(b, a);
    if (!fromInside)
    {
        if (le_s(0.0f, ctx->f[0]))
        {
            ctx->f[0] = mul_s(ctx->f[0], ctx->f[0]);
            if (le_s(disc, ctx->f[0]))
            {
                ret(ctx, 0);
                return;
            }
        }
    }
    else
    {
        if (le_s(0.0f, ctx->f[0]))
        {
            ret(ctx, 0);
            return;
        }
        ctx->f[0] = mul_s(ctx->f[0], ctx->f[0]);
        if (le_s(ctx->f[0], disc))
        {
            ret(ctx, 0);
            return;
        }
    }
    ctx->f[0] = mul_s(fromInside ? -1.0f : 1.0f, sqrt_s(disc));
    ctx->f[0] = sub_s(b, ctx->f[0]);
    st(out, ctx->f[0]);
    ret(ctx, 1);
}
