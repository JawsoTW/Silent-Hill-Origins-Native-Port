// 0x2CBFC0 ClosestSegmentParams(p1, d1, p2, d2, sOut, tOut, spanOut; f12 sMin, f13 sMax, f14 tMin, f15 tMax): the
// parameters s and t of the nearest points p1 + s*d1 and p2 + t*d2 of two lines, each kept in its range. With
// a = d1.d1, e = d2.d2, b = d1.d2, c = d1.r, f = d2.r (r = p2 - p1; each dot (x0*y0 + x1*y1) + x2*y2):
//   a = 0: s = sMin, and t = -f / e clamped (tMin when e is also 0);
//   e = 0: t = tMin, s = c / a clamped;
//   a*e - b^2 <= a*e * eps (gp-0x7DD4, the lines parallel): the range of s the t range covers
//     (c/a + b/a * t for both ends) is clipped to [sMin, sMax]; when it misses, s and t are the touching ends,
//     otherwise s = its low end, *spanOut = its length and t = (s*b - f) / e;
//   else s = (c*e - f*b) / den and t = (c*b - f*a) / den, but a clamped s gives t = (s*b - f) / e, and a clamped t
//     gives s = (t*b + c) / a again, both clamped.
// *spanOut is 0 except in the parallel overlap. Returns 1 for the general case, else 0. Clamping compares the
// numerators with the range ends times the divisor, as the game does; f0 is left as the game leaves it.
// 0x20-byte frame: r +0, f20 +0x10, f21 +0x18 (no calls, no ra).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2CBFC0, ClosestSegmentParams, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p1 = reg(ctx, 4), d1 = reg(ctx, 5), p2 = reg(ctx, 6), d2 = reg(ctx, 7);
    const uint32_t sOut = reg(ctx, 8), tOut = reg(ctx, 9), spanOut = reg(ctx, 10);
    const float sMin = ctx->f[12], sMax = ctx->f[13], tMin = ctx->f[14], tMax = ctx->f[15];
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    g.stf(sp + 0x18u, ctx->f[21]);
    g.stf(sp + 0x10u, ctx->f[20]);
    const auto dot = [](float x0, float y0, float x1, float y1, float x2, float y2) {
        return add_s(add_s(mul_s(x0, y0), mul_s(x1, y1)), mul_s(x2, y2));
    };
    const float d1x = g.ldf(d1), d1y = g.ldf(d1 + 4u), d1z = g.ldf(d1 + 8u);
    const float d2x = g.ldf(d2), d2y = g.ldf(d2 + 4u), d2z = g.ldf(d2 + 8u);
    const float a = dot(d1x, d1x, d1y, d1y, d1z, d1z), e = dot(d2x, d2x, d2y, d2y, d2z, d2z);
    const float rz = sub_s(g.ldf(p2 + 8u), g.ldf(p1 + 8u));
    const float rx = sub_s(g.ldf(p2), g.ldf(p1));
    float f0 = g.ldf(p1 + 4u);
    const float ry = sub_s(g.ldf(p2 + 4u), f0);
    g.stf(sp + 8u, rz);
    g.stf(sp, rx);
    g.stf(sp + 4u, ry);
    uint32_t result = 0;
    // clamps num / den into [lo, hi] (compared as num against lo*den and hi*den); the game's f0 follows
    const auto clampDiv = [&](uint32_t to, float num, float den, float lo, float hi) {
        if (le_s(num, mul_s(lo, den)))
            g.stf(to, lo);
        else if (f0 = mul_s(hi, den), le_s(f0, num))
            g.stf(to, hi);
        else
            g.stf(to, f0 = div_s(num, den));
    };
    // general-case clamp with strict compares: true when num / den was clamped
    const auto clampStrict = [&](uint32_t to, float num, float den, float lo, float hi) {
        if (lt_s(num, mul_s(lo, den)))
        {
            g.stf(to, lo);
            return true;
        }
        f0 = mul_s(hi, den);
        if (lt_s(f0, num))
        {
            g.stf(to, hi);
            return true;
        }
        return false;
    };

    if (eq_s(a, 0.0f))
    {
        g.stf(sOut, sMin);
        g.st32(spanOut, 0);
        if (eq_s(e, 0.0f))
            g.stf(tOut, tMin);
        else
        {
            f0 = dot(g.ldf(d2), rx, g.ldf(d2 + 4u), ry, g.ldf(d2 + 8u), rz);
            clampDiv(tOut, neg_s(f0), e, tMin, tMax);
        }
    }
    else if (eq_s(e, 0.0f))
    {
        g.stf(tOut, tMin);
        g.st32(spanOut, 0);
        const float c = dot(g.ldf(d1), rx, g.ldf(d1 + 4u), ry, f0 = g.ldf(d1 + 8u), rz);
        f0 = mul_s(f0, rz);
        clampDiv(sOut, c, a, sMin, sMax);
    }
    else
    {
        const float eps = g.ldf(reg(ctx, 28) - 0x7DD4u);
        const float b = dot(d1x, d2x, d1y, d2y, d1z, d2z);
        const float ae = mul_s(a, e);
        const float den = sub_s(ae, mul_s(b, b));
        const float ff = dot(d2x, rx, d2y, ry, d2z, rz);
        f0 = mul_s(d2z, rz);
        const float c = dot(d1x, rx, d1y, ry, d1z, rz);
        // s again from a clamped t: (t*b + c) / a, clamped
        const auto sFromT = [&]() {
            f0 = mul_s(g.ldf(tOut), b);
            const float num = add_s(f0, c);
            if (!clampStrict(sOut, num, a, sMin, sMax))
                g.stf(sOut, f0 = div_s(num, a));
        };
        if (lt_s(mul_s(ae, eps), den))
        {
            result = 1;
            f0 = mul_s(c, e);
            const float sNum = sub_s(f0, mul_s(ff, b));
            if (clampStrict(sOut, sNum, den, sMin, sMax))
            {
                f0 = mul_s(g.ldf(sOut), b);
                const float tNum = sub_s(f0, ff);
                if (clampStrict(tOut, tNum, e, tMin, tMax))
                    sFromT();
                else
                    g.stf(tOut, f0 = div_s(tNum, e));
            }
            else
            {
                f0 = mul_s(ff, a);
                const float tNum = sub_s(mul_s(c, b), f0);
                if (clampStrict(tOut, tNum, den, tMin, tMax))
                    sFromT();
                else
                {
                    const float k = div_s(1.0f, den);
                    g.stf(sOut, mul_s(sNum, k));
                    g.stf(tOut, f0 = mul_s(tNum, k));
                }
            }
            g.st32(spanOut, 0);
        }
        else
        {
            const float inv = div_s(1.0f, ae);
            const float k = mul_s(e, inv);
            const float base = mul_s(c, k), slope = mul_s(b, k);
            const bool up = lt_s(0.0f, slope);
            // (as the game names them: "low" is compared with sMin, "high" with sMax, whichever way s runs)
            const float lowT = up ? tMax : tMin, highT = up ? tMin : tMax;
            const float sLow = add_s(base, mul_s(lowT, slope));
            f0 = add_s(base, mul_s(highT, slope));
            if (le_s(sLow, sMin))
            {
                g.stf(sOut, sMin);
                g.st32(spanOut, 0);
                g.stf(tOut, lowT);
            }
            else if (le_s(sMax, f0))
            {
                g.stf(sOut, sMax);
                g.st32(spanOut, 0);
                g.stf(tOut, highT);
            }
            else
            {
                f0 = max_s(f0, sMin);
                const float span = sub_s(min_s(sLow, sMax), f0);
                g.stf(sOut, f0);
                const float scale = mul_s(a, inv);
                g.stf(spanOut, span);
                f0 = mul_s(sub_s(mul_s(g.ldf(sOut), b), ff), scale);
                g.stf(tOut, f0);
            }
        }
    }
    ctx->f[0] = f0;
    ctx->f[20] = g.ldf(sp + 0x10u);
    ctx->f[21] = g.ldf(sp + 0x18u);
    setReg(ctx, 2, result);
    retVoid(ctx);
}
