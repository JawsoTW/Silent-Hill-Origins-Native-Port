// 0x2846F0 SetSplinePoints (spline, points): fits the spline's control points (+0x38, 12-byte vectors; count from 0x2860B8) to pass through
// `points`. Open splines (+0xC == 1) blend up to 10 points per control point with the weight matrix for that size (table at
// 0x706380; error 0x80000016 when missing), the first and last half using the end rows, then copy point 2 to 0 and n-1 to
// n+1. Closed splines (+0xC == 2) use two integer series k[i] = 4k[i-1] - k[i-2] (start 1,3 / 1,5 for odd sizes, 1,4 / 1,2
// for even; scratch from the allocator hooks, error 0x80000013 when one can't be had), weigh the points on both sides of
// each one (wrapping round) with the second, divide by the last term of the first, and wrap points 0 / n+1 / n+2. Any
// other type reports error 1. Returns the spline, or 0 on an error
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2846F0, SetSplinePoints, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x130);
    const uint32_t spline = arg(ctx, 0), points = arg(ctx, 1);
    const uint32_t sp = frame.at(0), cps = spline + 0x38, hooks = 0x730FC8u;
    g.st32(sp + 0x70, spline);
    g.st32(sp + 0x74, cps);
    jal(rdram, ctx, runtime, 0x2860B8u, {spline});
    const int32_t n = static_cast<int32_t>(reg64(ctx, 2));
    const auto fail = [&](uint32_t record, uint32_t code, uint32_t detail) {
        g.st32(record, 0x102);
        jal(rdram, ctx, runtime, 0x24A120u, {code, detail});
        g.st32(record + 4, static_cast<uint32_t>(reg64(ctx, 2)));
        jal(rdram, ctx, runtime, 0x24A068u, {record});
        ret(ctx, 0);
    };
    const auto copyVector = [&](uint32_t to, uint32_t from) {
        for (uint32_t k = 0; k < 12; k += 4)
            g.st32(to + k, g.ld32(from + k));
    };
    const auto point = [&](int32_t index) { return cps + static_cast<uint32_t>(index) * 12; };
    const auto source = [&](int32_t index) { return points + static_cast<uint32_t>(index) * 12; };
    const uint32_t type = g.ld32(spline + 0xC);
    const int32_t m = n < 11 ? n : 10; // points blended per control point
    const int32_t half = m / 2;
    if (type == 1)
    {
        const uint32_t weights = g.ld32(0x706380u + static_cast<uint32_t>(m) * 4);
        if (weights == 0)
        {
            fail(sp + 0x10, 0x80000016u, 1);
            return;
        }
        for (int32_t i = 0; i < n; ++i)
        {
            int32_t row, first;
            if (i < half)
                row = i, first = 0; // the start rows
            else if (i < n - half)
                row = half, first = i - half; // the middle row, sliding along
            else
                row = m - n + i, first = n - m; // the end rows
            float x = 0.0f, y = 0.0f, z = 0.0f;
            for (int32_t k = 0; k < m; ++k)
            {
                const float w = g.ldf(weights + static_cast<uint32_t>(row * m + k) * 4);
                const uint32_t p = source(first + k);
                const float px = mul_s(g.ldf(p), w), py = mul_s(g.ldf(p + 4), w), pz = mul_s(g.ldf(p + 8), w);
                if (k == 0 && (m & 1)) // the game starts odd sizes with a product, even ones by adding to 0
                    x = px, y = py, z = pz;
                else
                    x = add_s(x, px), y = add_s(y, py), z = add_s(z, pz);
            }
            g.stf(sp, x);
            g.stf(sp + 4, y);
            g.stf(sp + 8, z);
            copyVector(point(i + 1), sp);
            ctx->f[0] = x; // left in f0
        }
        copyVector(point(0), point(2));
        copyVector(point(n + 1), point(n - 1));
        ret(ctx, spline);
        return;
    }
    if (type != 2)
    {
        setReg(ctx, 5, 1); // a1 still 1 from the type test
        fail(sp + 0x60, 1, 1);
        return;
    }
    const bool odd = (m & 1) != 0;
    const auto series = [&](uint32_t at, uint32_t second, int32_t length) {
        g.st32(at, 1);
        g.st32(at + 4, second);
        for (int32_t k = 2; k < length; ++k)
            g.st32(at + k * 4, (g.ld32(at + (k - 1) * 4) << 2) - g.ld32(at + (k - 2) * 4));
    };
    g.st32(sp + 0x78, static_cast<uint32_t>(m >> 31));
    const int32_t firstLength = odd ? half + 1 : half;
    const uint32_t firstSize = static_cast<uint32_t>(firstLength) * 4;
    jal(rdram, ctx, runtime, g.ld32(hooks + 0x108), {firstSize, 0x30102});
    const uint32_t first = static_cast<uint32_t>(reg64(ctx, 2));
    if (first == 0)
    {
        fail(sp + (odd ? 0x20 : 0x40), 0x80000013u, firstSize);
        return;
    }
    series(first, odd ? 3 : 4, firstLength);
    const float scale = div_s(1.0f, cvtsw(static_cast<int32_t>(g.ld32(first + static_cast<uint32_t>(firstLength - 1) * 4))));
    jal(rdram, ctx, runtime, g.ld32(hooks + 0x10C), {first});
    const uint32_t secondSize = static_cast<uint32_t>(half + 1) * 4;
    jal(rdram, ctx, runtime, g.ld32(hooks + 0x108), {secondSize, 0x30102});
    const uint32_t k = static_cast<uint32_t>(reg64(ctx, 2));
    if (k == 0)
    {
        setReg(ctx, 8, 0); // t0 holds the failed result
        fail(sp + (odd ? 0x30 : 0x50), 0x80000013u, secondSize);
        return;
    }
    series(k, odd ? 5 : 2, half + 1);
    for (int32_t j = half - 1; j >= 0; j -= 2)
        g.st32(k + j * 4, 0u - g.ld32(k + j * 4));
    const auto term = [&](int32_t j) { return cvtsw(static_cast<int32_t>(g.ld32(k + static_cast<uint32_t>(j) * 4))); };
    if (n > 0)
    {
        const float centre = term(half);
        for (int32_t i = 0; i < n; ++i)
        {
            const uint32_t p = source(i % n);
            float x = mul_s(g.ldf(p), centre), y = mul_s(g.ldf(p + 4), centre), z = mul_s(g.ldf(p + 8), centre);
            const auto add = [&](uint32_t q, float w) {
                x = add_s(x, mul_s(g.ldf(q), w));
                y = add_s(y, mul_s(g.ldf(q + 4), w));
                z = add_s(z, mul_s(g.ldf(q + 8), w));
            };
            for (int32_t a = 1; a < half + 1; ++a) // the points after it
                add(source((i + a) % n), term(half - a));
            if (1 < (m + 1) / 2)
                for (int32_t b = 0; b < ((m + 1) >> 1) - 1; ++b) // and before it
                    add(source((n + i - 1 - b) % n), term(half - 1 - b));
            g.stf(sp, x);
            g.stf(sp + 4, y);
            g.stf(sp + 8, z);
            const uint32_t out = point(i + 1);
            g.stf(out, mul_s(x, scale));
            g.stf(out + 4, mul_s(y, scale));
            g.stf(out + 8, mul_s(z, scale));
        }
    }
    copyVector(point(0), point(n));
    copyVector(point(n + 1), point(1));
    copyVector(point(n + 2), point(2));
    jal(rdram, ctx, runtime, g.ld32(hooks + 0x10C), {k});
    ret(ctx, spline);
}
