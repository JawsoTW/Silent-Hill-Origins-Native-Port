// 0x2D0D30 FindPairContact(-, pair, normalOut, depthOut, distOut; f12 margin, f13 step): the contact of a pair for
// the VU0 collision path: 0x2D56F0(0x336300), 0x2D4ED8(), then the pair is moved to the scratchpad
// (CopyPairToScratchpad 0x2D4BE8; the pair used from here is what it returns). With radii rA / rB (geometry +0x4C):
//   A's type (geometry +0x5C, halfword) 1 (a plane, axis at frame +0x20): normal = -axis, B's support point along it
//     (0x2A9890(B's geometry, B's frame, normal, &point)); with a = normal . A's position - rA and
//     b = normal . point + rB: *depthOut = (a + b) * 0.5, *distOut = a - b; returns 1.
//   B's type 1: the same the other way round (normal = B's axis, A's support point, a with rB, b with rA).
//   Otherwise dir = 0x2D0320(pair, &dir) gives a starting distance; hi = step * gp-0x7D8C (plus that distance when
//   it is below it), lo = 0, s = 0; up to four rounds of GjkDistance 0x2CFF40(pair, dir * s, work, &n, &depth,
//   &dist) with f12 = rA + rB + margin + s, f13 = step:
//     a hit (non-0 with dist above 0): hi = s, the normal, depth and dist kept; it stops when s is 0 or dist is
//       below the margin; else with d = n . dir above FLT_MIN, s = hi - (dist / d) * gp-0x7D88 when dist / d is
//       below hi, else lo * gp-0x7D88 + hi * gp-0x7D84, and lo = s when s is below lo;
//     a miss: lo = s, then s = (s + hi) * 0.5 after a hit, else s = hi (hi grows by step first when s was hi).
//   No hit: 0. Else (unless hi is 0) d = n . dir, *depthOut -= d * hi * 0.5, *distOut -= d * hi; then
//   *depthOut -= (rA - rB) * 0.5, *distOut -= rA + rB; returns 1.
// f0 is left as the game leaves it.
// 0x160-byte frame: dir +0, the scaled dir +0x10, n +0x20, work +0x30, depth +0x50, dist +0x54, the two pointers
// +0x58 / +0x5C, ra +0x60, fp +0x70, s7..s0 +0x80..+0xF0, f20..f31 +0x100..+0x158.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2D0D30, FindPairContact, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t pairIn64 = reg64(ctx, 5);
    const uint32_t normal = reg(ctx, 6), depthOut = reg(ctx, 7), distOut = reg(ctx, 8);
    const float margin = ctx->f[12], step = ctx->f[13];
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x160);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[8] = {0xF0, 0xE0, 0xD0, 0xC0, 0xB0, 0xA0, 0x90, 0x80}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x70u, saved[16]);
    g.st64(sp + 0x78u, saved[17]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x60u, ra);
    for (int i = 0; i < 12; ++i)
        g.stf(sp + 0x100u + i * 8u, ctx->f[20 + i]);
    float f0 = 0.0f;
    const auto finish = [&](uint32_t result) {
        ctx->f[0] = f0;
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        for (int i = 0; i < 12; ++i)
            ctx->f[20 + i] = g.ldf(sp + 0x100u + i * 8u);
        setReg(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const auto dot = [](float x0, float y0, float x1, float y1, float x2, float y2) {
        return add_s(add_s(mul_s(x0, y0), mul_s(x1, y1)), mul_s(x2, y2));
    };
    const auto dotAt = [&](uint32_t a, uint32_t b) {
        return dot(g.ldf(a), g.ldf(b), g.ldf(a + 4u), g.ldf(b + 4u), g.ldf(a + 8u), g.ldf(b + 8u));
    };
    setReg(ctx, 4, 0x336300u);
    fn(0x2D56F0u);
    fn(0x2D4ED8u);
    setReg64(ctx, 4, pairIn64);
    const uint64_t pair64 = fn(0x2D4BE8u);
    const uint32_t pair = static_cast<uint32_t>(pair64);
    const uint32_t a = g.ld32(pair), b = g.ld32(pair + 4u);
    const uint32_t geoA = g.ld32(a + 8u), geoB = g.ld32(b + 8u);
    const float rA = g.ldf(geoA + 0x4Cu), rB = g.ldf(geoB + 0x4Cu);
    setReg(ctx, 8, 1); // t0
    setReg(ctx, 5, a);
    setReg(ctx, 7, b);
    setReg(ctx, 4, geoA);
    setReg(ctx, 6, geoB);
    const uint32_t point = sp + 0x10u;
    // a plane on one side: the other's support point along the normal
    const auto planeContact = [&](uint32_t planeObj, uint32_t other, bool flip, float rPlane, float rOther) {
        if (flip)
        {
            const uint32_t axis = g.ld32(planeObj + 0x10u) + 0x20u;
            for (uint32_t c = 0; c < 3; ++c)
                g.stf(normal + c * 4u, neg_s(g.ldf(axis + c * 4u)));
            setReg(ctx, 4, g.ld32(other + 8u));
            setReg(ctx, 5, g.ld32(other + 0x10u));
        }
        else
        {
            const uint32_t axis = g.ld32(planeObj + 0x10u) + 0x20u;
            const uint32_t x = g.ld32(axis), y = g.ld32(axis + 4u), z = g.ld32(axis + 8u);
            g.st32(normal, x);
            g.st32(normal + 4u, y);
            g.st32(normal + 8u, z);
            setReg(ctx, 4, g.ld32(g.ld32(pair) + 8u));
            setReg(ctx, 5, g.ld32(g.ld32(pair) + 0x10u));
        }
        setReg(ctx, 6, normal);
        setReg(ctx, 7, point);
        fn(0x2A9890u);
        const uint32_t planeNow = flip ? g.ld32(pair) : g.ld32(pair + 4u);
        const uint32_t pos = g.ld32(planeNow + 0x10u) + 0x30u;
        const float n0 = g.ldf(normal), n1 = g.ldf(normal + 4u), n2 = g.ldf(normal + 8u);
        const float onPlane = dot(g.ldf(pos), n0, g.ldf(pos + 4u), n1, g.ldf(pos + 8u), n2);
        const float onOther = dot(g.ldf(point), n0, g.ldf(point + 4u), n1, g.ldf(point + 8u), n2);
        const float pa = sub_s(onPlane, rPlane), pb = add_s(onOther, rOther);
        g.stf(sp + 0x50u, pb);
        f0 = mul_s(add_s(pb, pa), 0.5f);
        g.stf(depthOut, f0);
        g.stf(distOut, sub_s(pa, pb));
        finish(1);
    };
    if (g.ld16(g.ld32(geoA + 0x5Cu)) == 1u)
        return planeContact(a, b, true, rA, rB);
    if (g.ld16(g.ld32(geoB + 0x5Cu)) == 1u)
        return planeContact(b, a, false, rB, rA);

    const uint32_t dir = sp, scaled = sp + 0x10u, work = sp + 0x30u, n = sp + 0x20u;
    const uint32_t depth = sp + 0x50u, dist = sp + 0x54u;
    setReg64(ctx, 4, pair64);
    setReg(ctx, 5, dir);
    call(rdram, ctx, runtime, 0x2D0320u);
    const float start = ctx->f[0];
    g.stf(depth, start);
    float hi = mul_s(step, g.ldf(gp - 0x7D8Cu));
    if (lt_s(hi, start))
        hi = add_s(hi, start);
    const float both = add_s(rA, rB);
    const float shrink = g.ldf(gp - 0x7D88u), keep = g.ldf(gp - 0x7D84u);
    const float reach = add_s(both, margin);
    g.st32(sp + 0x58u, scaled);
    g.st32(sp + 0x5Cu, work);
    float lo = 0.0f, s = 0.0f;
    bool hit = false;
    for (uint32_t round = 0; round < 4; ++round)
    {
        for (uint32_t c = 0; c < 3; ++c)
            g.stf(scaled + c * 4u, mul_s(g.ldf(dir + c * 4u), s));
        setReg64(ctx, 4, pair64);
        ctx->f[12] = add_s(reach, s);
        setReg(ctx, 5, g.ld32(sp + 0x58u));
        setReg(ctx, 6, g.ld32(sp + 0x5Cu));
        setReg(ctx, 7, n);
        setReg(ctx, 8, depth);
        setReg(ctx, 9, dist);
        ctx->f[13] = step;
        const uint64_t found = fn(0x2CFF40u);
        const float d5 = g.ldf(dist);
        bool missed = true;
        if (found != 0)
        {
            f0 = g.ldf(depth);
            if (lt_s(0.0f, d5))
            {
                missed = false;
                hi = s;
                setReg64(ctx, 4, g.ld64(n));
                setReg(ctx, 5, g.ld32(n + 8u));
                g.st64(normal, reg64(ctx, 4)); // (sdl / sdr: 8 bytes, then the word)
                g.st32(normal + 8u, reg(ctx, 5));
                g.stf(depthOut, f0);
                hit = true;
                g.stf(distOut, d5);
                if (eq_s(hi, 0.0f))
                    break;
                f0 = g.ldf(dir);
                if (lt_s(d5, margin))
                    break;
                f0 = dotAt(normal, dir);
                g.stf(depth, f0);
                if (lt_s(fbits(0x00800000u), f0))
                {
                    const float q = div_s(d5, f0);
                    if (lt_s(q, hi))
                        s = sub_s(hi, mul_s(q, shrink));
                    else
                        s = add_s(mul_s(lo, shrink), mul_s(hi, keep));
                    if (lt_s(s, lo))
                        lo = s;
                }
            }
        }
        if (missed)
        {
            lo = s;
            if (hit)
                s = mul_s(add_s(s, hi), 0.5f);
            else
            {
                if (eq_s(s, hi))
                    hi = add_s(hi, step);
                s = hi;
            }
        }
        f0 = g.ldf(dir);
    }
    if (!hit)
        return finish(0);
    if (!eq_s(hi, 0.0f))
    {
        const float d = dotAt(normal, dir);
        g.stf(depth, d);
        const float k = mul_s(d, hi);
        g.stf(depthOut, sub_s(g.ldf(depthOut), mul_s(k, 0.5f)));
        g.stf(distOut, sub_s(g.ldf(distOut), k));
    }
    g.stf(depthOut, sub_s(g.ldf(depthOut), mul_s(sub_s(rA, rB), 0.5f)));
    f0 = sub_s(g.ldf(distOut), both);
    g.stf(distOut, f0);
    finish(1);
}
