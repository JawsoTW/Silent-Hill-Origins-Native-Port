// 0x2D0320 FindSeparatingAxis(pair, dirOut): the axis along which the two objects of the pair (+0 A, +4 B; geometry
// +8 with its type record +0x5C, frame +0x10) are furthest apart. Returns that gap in f0 and the axis in dirOut.
//   The first axis: when A's (or else B's) type +0 (16 bits) is 4, the vector 0x2D44A8(that geometry) returns;
//     otherwise the direction from B's box centre to A's (0x2A9F80(geometry, frame, 0, &box) gives min +0 / max +0x10;
//     centre = max + (min - max) * 0.5), normalized by 0x2B4830(&axis, &difference).
//   Then the world X, Y and Z axes, A's frame rows +0 / +0x10 / +0x20 and B's.
//   For each axis 0x2AA0A8(geometry, frame, axis, &min, &max) gives A's extent and then B's (a 0 return skips the
//   axis). gapA = minA - maxB, gapB = minB - maxA: when gapB < gapA, a gapA not below the best so far makes it the
//   best with the axis itself; otherwise a gapB not below the best makes it the best with the axis negated. The best
//   starts at -FLT_MAX (0x6B3B6C).
// 0x140-byte frame: the box +0, the difference +0x20, the axis +0x30, the extents min / max of A then B per axis at
// +0x40 + i * 0x10, ra +0xE0, s3..s0 +0xF0..+0x120, f20 +0x130.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2D0320, FindSeparatingAxis, ps2x_decomp::Calls | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pair = reg(ctx, 4), dirOut = reg(ctx, 5);
    Frame f(ctx, 0x140);
    const uint32_t sp = f.at(0);
    uint64_t saved[8]; // s0-s3
    std::memcpy(saved, &ctx->r[16], 8 * sizeof(uint64_t));
    const int slotOf[4] = {0x120, 0x110, 0x100, 0xF0}; // s0..s3
    for (int i = 0; i < 4; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0xE0u, reg64(ctx, 31));
    const float f20 = ctx->f[20];
    g.stf(sp + 0x130u, f20);
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg(ctx, 2); };
    const auto copy3 = [&](uint32_t to, uint32_t from) {
        const uint32_t x = g.ld32(from), y = g.ld32(from + 4u), z = g.ld32(from + 8u);
        g.st32(to, x);
        g.st32(to + 4u, y);
        g.st32(to + 8u, z);
    };
    const uint32_t box = sp, difference = sp + 0x20u, axis = sp + 0x30u;

    const uint32_t a = g.ld32(pair);
    const uint32_t geoA = g.ld32(a + 8u);
    uint32_t vectorOf = 0;
    if (g.ld16(g.ld32(geoA + 0x5Cu)) == 4u)
        vectorOf = geoA;
    else
    {
        const uint32_t geoB = g.ld32(g.ld32(pair + 4u) + 8u);
        if (g.ld16(g.ld32(geoB + 0x5Cu)) == 4u)
        {
            vectorOf = geoB;
            setReg(ctx, 5, geoB);
        }
    }
    if (vectorOf != 0)
    {
        setReg(ctx, 4, vectorOf);
        setReg(ctx, 6, a);
        setReg(ctx, 7, 4);
        copy3(axis, fn(0x2D44A8u));
    }
    else
    {
        // the centre of an object's box, stored at `to`
        const auto centre = [&](uint32_t obj, uint32_t to, float *c) {
            setReg(ctx, 4, g.ld32(obj + 8u));
            setReg(ctx, 5, g.ld32(obj + 0x10u));
            setReg(ctx, 6, 0);
            setReg(ctx, 7, box);
            fn(0x2A9F80u);
            for (uint32_t k = 0; k < 3; ++k)
            {
                const float hi = g.ldf(box + 0x10u + k * 4u);
                c[k] = add_s(hi, mul_s(sub_s(g.ldf(box + k * 4u), hi), 0.5f));
            }
            for (uint32_t k = 0; k < 3; ++k)
                g.stf(to + k * 4u, c[k]);
        };
        float ca[3], cb[3];
        centre(a, difference, ca);
        centre(g.ld32(pair + 4u), axis, cb);
        for (uint32_t k = 0; k < 3; ++k)
            g.stf(difference + k * 4u, sub_s(g.ldf(difference + k * 4u), cb[k]));
        setReg(ctx, 4, axis);
        setReg(ctx, 5, difference);
        fn(0x2B4830u);
    }

    float best = g.ldf(0x6B3B6Cu); // -FLT_MAX
    // one axis; out = the extents (A's min / max, then B's); interleaved: the negated axis is read and stored one
    // component at a time (the frame rows), otherwise all three are read first
    const auto tryAxis = [&](uint32_t ax, uint32_t out, bool interleaved) {
        const uint32_t objA = g.ld32(pair);
        setReg(ctx, 4, g.ld32(objA + 8u));
        setReg(ctx, 5, g.ld32(objA + 0x10u));
        setReg(ctx, 6, ax);
        setReg(ctx, 7, out);
        setReg(ctx, 8, out + 4u);
        if (fn(0x2AA0A8u) == 0)
            return;
        const uint32_t objB = g.ld32(pair + 4u);
        setReg(ctx, 4, g.ld32(objB + 8u));
        setReg(ctx, 5, g.ld32(objB + 0x10u));
        setReg(ctx, 6, ax);
        setReg(ctx, 7, out + 8u);
        setReg(ctx, 8, out + 0xCu);
        if (fn(0x2AA0A8u) == 0)
            return;
        const float gapA = sub_s(g.ldf(out), g.ldf(out + 0xCu)), gapB = sub_s(g.ldf(out + 8u), g.ldf(out + 4u));
        if (lt_s(gapB, gapA))
        {
            if (lt_s(gapA, best))
                return;
            copy3(dirOut, ax);
            best = gapA;
        }
        else
        {
            if (lt_s(gapB, best))
                return;
            best = gapB;
            if (interleaved)
                for (uint32_t k = 0; k < 3; ++k)
                    g.stf(dirOut + k * 4u, neg_s(g.ldf(ax + k * 4u)));
            else
            {
                const float x = g.ldf(ax), y = g.ldf(ax + 4u), z = g.ldf(ax + 8u);
                g.stf(dirOut, neg_s(x));
                g.stf(dirOut + 4u, neg_s(y));
                g.stf(dirOut + 8u, neg_s(z));
            }
        }
    };
    tryAxis(axis, sp + 0x40u, false);
    for (uint32_t k = 0; k < 3; ++k) // world X, Y, Z
    {
        g.stf(axis + k * 4u, 1.0f);
        g.st32(axis + ((k + 1u) % 3u) * 4u, 0);
        g.st32(axis + ((k + 2u) % 3u) * 4u, 0);
        tryAxis(axis, sp + 0x50u + k * 0x10u, false);
    }
    for (uint32_t k = 0; k < 3; ++k) // A's frame rows
        tryAxis(g.ld32(g.ld32(pair) + 0x10u) + k * 0x10u, sp + 0x80u + k * 0x10u, true);
    for (uint32_t k = 0; k < 3; ++k) // B's frame rows
        tryAxis(g.ld32(g.ld32(pair + 4u) + 0x10u) + k * 0x10u, sp + 0xB0u + k * 0x10u, true);

    ctx->f[0] = best;
    // s0-s3 and ra are read back from the frame, as the game does: the last extent's max (+0xDC) is passed out,
    // and a callee's write next to it can reach ra's slot
    for (int i = 0; i < 4; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, 8 * sizeof(uint64_t));
    setReg64(ctx, 31, g.ld64(sp + 0xE0u));
    ctx->f[20] = g.ldf(sp + 0x130u);
    retVoid(ctx);
}
