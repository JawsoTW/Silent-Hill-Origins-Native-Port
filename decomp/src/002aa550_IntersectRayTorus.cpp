// 0x2AA550 IntersectRayTorus (out, centre, dir, origin, axis (t0), R f12, r f13): the ray origin + t * dir against the torus of tube radius r
// round a circle of radius R about the unit axis through centre. The quartic's constant term says whether the origin is
// inside: without out, 1 when inside; inside: out = (0, 1), 1. Otherwise the quartic's five coefficients go on the stack and
// 0x2B39B8 (roots, 4, coefficients) finds the first root in [0, 1] (f12 / f13): out = (root, 1) and 1, or 0
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2AA550, IntersectRayTorus, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t sp = frame.at(0);
    const uint32_t out = arg(ctx, 0), centre = arg(ctx, 1), dir = arg(ctx, 2), origin = arg(ctx, 3), axis = arg(ctx, 4);
    const auto ld = [&](uint32_t at) { return fbits(g.ld32(at)); };
    const auto st = [&](uint32_t at, float v) { uint32_t b; std::memcpy(&b, &v, 4); g.st32(at, b); };
    const float wx = sub_s(ld(origin), ld(centre)), wy = sub_s(ld(origin + 4), ld(centre + 4)), wz = sub_s(ld(origin + 8), ld(centre + 8));
    st(sp + 8, wz);
    st(sp, wx);
    st(sp + 4, wy);
    const float ax = ld(axis), ay = ld(axis + 4), az = ld(axis + 8);
    const float four = 4.0f;
    const float R2 = mul_s(ctx->f[12], ctx->f[12]), r2 = mul_s(ctx->f[13], ctx->f[13]);
    const float along = add_s(add_s(mul_s(wx, ax), mul_s(wy, ay)), mul_s(wz, az));
    const float ww = add_s(add_s(mul_s(wx, wx), mul_s(wy, wy)), mul_s(wz, wz));
    const float sum = add_s(R2, r2), sum2 = add_s(sum, sum), diff = sub_s(R2, r2);
    // constant term: ww^2 - 2 (R^2 + r^2) ww + 4 R^2 along^2 + (R^2 - r^2)^2
    const float e = add_s(add_s(sub_s(mul_s(ww, ww), mul_s(sum2, ww)), mul_s(mul_s(R2, mul_s(along, four)), along)), mul_s(diff, diff));
    st(sp + 0x10, e);
    const bool inside = lt_s(e, 0.0f);
    ctx->f[0] = e;
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, inside ? 1 : 0);
        return;
    }
    if (inside)
    {
        st(out, 0.0f);
        ctx->f[0] = 1.0f;
        st(out + 4, 1.0f);
        ret(ctx, 1);
        return;
    }
    const float dx = ld(dir), dy = ld(dir + 4), dz = ld(dir + 8);
    const float wd = add_s(add_s(mul_s(dx, wx), mul_s(dy, wy)), mul_s(dz, wz));
    const float dd = add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), mul_s(dz, dz));
    const float dAlong = add_s(add_s(mul_s(dx, ax), mul_s(dy, ay)), mul_s(dz, az));
    const float minus4 = -4.0f;
    const float t2 = add_s(sub_s(add_s(add_s(mul_s(dd, ww), mul_s(add_s(wd, wd), wd)), add_s(mul_s(dd, ww), mul_s(add_s(wd, wd), wd))),
                                 mul_s(sum2, dd)),
                           mul_s(mul_s(R2, mul_s(dAlong, four)), dAlong));
    const float t1 = mul_s(add_s(mul_s(wd, sub_s(ww, sum)), mul_s(mul_s(add_s(R2, R2), dAlong), along)), minus4);
    const float t3 = mul_s(dd, mul_s(wd, minus4));
    st(sp + 0x1C, t3);
    st(sp + 0x14, t1);
    st(sp + 0x18, t2);
    st(sp + 0x20, mul_s(dd, dd));
    ctx->f[12] = 0.0f; // roots between 0
    ctx->f[13] = 1.0f; // and 1
    jal(rdram, ctx, runtime, 0x2B39B8u, {sp + 0x60, 4, sp + 0x10});
    ctx->f[0] = ld(sp + 0x60);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    st(out + 4, 1.0f);
    st(out, ctx->f[0]);
    ret(ctx, 1);
}
