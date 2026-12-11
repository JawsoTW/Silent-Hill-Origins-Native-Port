// 0x2859C0 SplineFindPosition(spline, path, point, tangent, f12 where) (RenderWare RpSplineFindPosition): the point
// (and, when tangent is not 0, the unit tangent) at |where| along a B-spline (control point count +8, type +0xC,
// control points of 12 bytes from +0x38).
//   A closed spline (type 2) wraps where > 1 to its fraction (cvt.w.s, then the game's unsigned fix for a negative).
//   path 10 (smooth) uses where as it is; 11 (nice ends) eases it: 2t^2 up to 0.5, else -2t^2 - 1 + 4t; any other
//   path is an error (0x24A120(1) with code 0x102, set through 0x24A068) and gives 0.
//   where == 1 takes segment count - 4 and basis entry 255; else the segment is cvt.w.s((count - 3) * t) and the
//   entry cvt.w.s(its fraction * 256), the rest of that times 256 the blend between basis entries i and i + 1.
//   The point is P0 * B + P1 * A + P2 * C + P3 * D from the basis tables at gp-0x7798 (B), -0x779C (A), -0x77A0 (C),
//   -0x77A4 (D); the tangent the same from gp-0x7788, -0x778C, -0x7790, -0x7794, then normalised (0x24E998), and
//   {0, 1, 0} when its length is 0. Returns the point.
// PS2RECOMP-QUIRK: abs.s, c.lt.s / c.le.s / c.eq.s, cvt.w.s / cvt.s.w and float math through the upper_fpu helpers;
// f0 as the game leaves it.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x2859C0, SplineFindPosition, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40); // the game's stack frame: the error record at +0
    const uint32_t spline = arg(ctx, 0), path = arg(ctx, 1), point = arg(ctx, 2), tangent = arg(ctx, 3);
    const uint32_t gp = reg(ctx, 28);
    auto ldf = [&](uint32_t a) { return fbits(g.ld32(a)); };
    auto stf = [&](uint32_t a, float v) { g.st32(a, std::bit_cast<uint32_t>(v)); };
    const uint32_t points = spline + 0x38u;
    const uint32_t count = g.ld32(spline + 8u);
    float t = abs_s(ctx->f[12]);

    if (g.ld32(spline + 0xCu) == 2u)
    {
        ctx->f[0] = 1.0f;
        if (lt_s(1.0f, t)) // a closed loop: keep the fraction
        {
            const int32_t whole = cvtws(t);
            if (whole >= 0)
                ctx->f[0] = cvtsw(whole);
            else
            {
                const uint32_t u = static_cast<uint32_t>(whole);
                const float half = cvtsw(static_cast<int32_t>((u & 1u) | (u >> 1)));
                ctx->f[0] = add_s(half, half);
            }
            t = sub_s(t, ctx->f[0]);
        }
    }
    if (path == 0xBu) // nice ends
    {
        if (le_s(t, 0.5f))
        {
            ctx->f[0] = add_s(t, t);
            t = mul_s(t, ctx->f[0]);
        }
        else
        {
            const float four = mul_s(t, 4.0f);
            ctx->f[0] = add_s(mul_s(t, mul_s(t, -2.0f)), -1.0f);
            t = add_s(ctx->f[0], four);
        }
    }
    else if (path != 0xAu)
    {
        ctx->f[12] = t;
        g.st32(stackFrame.at(0), 0x102u);
        g.st32(stackFrame.at(4), call(rdram, ctx, runtime, 0x24A120u, {1}));
        call(rdram, ctx, runtime, 0x24A068u, {stackFrame.at(0)});
        return ret(ctx, 0);
    }

    uint32_t segment = count - 4u, entry = 0xFFu;
    if (!eq_s(t, 1.0f))
    {
        const float along = mul_s(cvtsw(static_cast<int32_t>(count - 3u)), t);
        segment = static_cast<uint32_t>(cvtws(along));
        const float fraction = mul_s(sub_s(along, cvtsw(static_cast<int32_t>(segment))), 256.0f);
        entry = static_cast<uint32_t>(cvtws(fraction));
        t = sub_s(fraction, cvtsw(static_cast<int32_t>(entry)));
    }
    else
        t = 1.0f;
    ctx->f[12] = t;
    const uint32_t p0 = segment * 12u + points;

    // basis table weight: entry i blended toward entry i + 1 by t
    auto weight = [&](uint32_t table) {
        const uint32_t at = entry * 4u + g.ld32(gp - table);
        const float w = ldf(at);
        return add_s(w, mul_s(t, sub_s(ldf(at + 4u), w)));
    };
    // out = P0 * w0 + P1 * w1 + P2 * w2 + P3 * w3, stored as the game goes; f0 ends as the last product
    auto blend = [&](uint32_t out, float w0, float w1, float w2, float w3) {
        float x = mul_s(ldf(p0), w0);
        stf(out, x);
        float y = mul_s(ldf(p0 + 4u), w0);
        stf(out + 4u, y);
        float z = mul_s(ldf(p0 + 8u), w0);
        stf(out + 8u, z);
        const float ws[3] = {w1, w2, w3};
        for (uint32_t k = 0; k < 3u; ++k)
        {
            const uint32_t pk = p0 + 12u * (k + 1u);
            x = add_s(x, mul_s(ldf(pk), ws[k]));
            stf(out, x);
            y = add_s(y, mul_s(ldf(pk + 4u), ws[k]));
            stf(out + 4u, y);
            ctx->f[0] = mul_s(ldf(pk + 8u), ws[k]);
            z = add_s(z, ctx->f[0]);
            stf(out + 8u, z);
        }
    };

    {
        const float a = weight(0x779Cu), b = weight(0x7798u), c = weight(0x77A0u), d = weight(0x77A4u);
        blend(point, b, a, c, d);
    }
    if (tangent != 0)
    {
        const float a = weight(0x778Cu), b = weight(0x7788u), c = weight(0x7790u), d = weight(0x7794u);
        blend(tangent, b, a, c, d);
        setReg(ctx, 6, p0);
        setReg(ctx, 7, p0 + 0xCu);
        call(rdram, ctx, runtime, 0x24E998u, {tangent, tangent});
        ctx->f[1] = 0.0f;
        if (eq_s(ctx->f[0], 0.0f))
        {
            ctx->f[0] = 1.0f;
            stf(tangent + 8u, 0.0f);
            stf(tangent + 4u, 1.0f);
            stf(tangent, 0.0f);
        }
    }
    return ret(ctx, point);
}
