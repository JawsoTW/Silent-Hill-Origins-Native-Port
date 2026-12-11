// 0x2CE908 PairSeparation(-, pair, normalOut, depthOut, distOut; f12 margin): how far apart the two objects of the
// pair (+0 A, +4 B; geometry +8 with its type record +0x5C, frame +0x10 with the position at +0x30) are.
//   Neither type has +0x39 set: the normal is A's position - B's, normalized by 0x2B4830(n, n) (gap = what it
//     returns) and the reference = normal . B's position.
//   A's type +0x38 is 2 (a plane: the axis at frame +0x20, the plane offset axis . position): B's extent along the
//     axis comes from 0x2AA0A8(B's geometry, B's frame, plane, &min, &max) (the plane record on the stack: axis,
//     -FLT_MAX (0x6B3B68), 0). The gap is the larger of offset - FLT_MAX - max (keeping the axis, reference max)
//     and min - offset (normal and reference flipped: -axis, -min) - as the game compares them.
//   B's type +0x38 is 2: the same with the roles swapped (A's extent; offset + the record's +0xC / +0x10 read back).
//   Otherwise 0x2CC3E8(pair, normalOut, &reference) gives the gap.
// Then *distOut = gap - A's radius - B's radius (geometry +0x4C), and unless that is above the margin
// *depthOut = reference + (rB - rA + gap) * 0.5. Returns 1.
// 0xB0-byte frame: the plane +0, the reference +0x20, min / max +0x24 / +0x28 (A a plane) or +0x2C / +0x30, ra +0x40,
// s3..s0 +0x50..+0x80, f20..f22 +0x90..+0xA0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2CE908, PairSeparation, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pair = reg(ctx, 5), normal = reg(ctx, 6), depthOut = reg(ctx, 7), distOut = reg(ctx, 8);
    const float margin = ctx->f[12];
    Frame f(ctx, 0xB0);
    const uint32_t sp = f.at(0);
    uint64_t saved[8]; // s0-s3
    std::memcpy(saved, &ctx->r[16], 8 * sizeof(uint64_t));
    const int slotOf[4] = {0x80, 0x70, 0x60, 0x50}; // s0..s3
    for (int i = 0; i < 4; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x40u, ra);
    const float f20 = ctx->f[20], f21 = ctx->f[21], f22 = ctx->f[22];
    g.stf(sp + 0xA0u, f22);
    g.stf(sp + 0x98u, f21);
    g.stf(sp + 0x90u, f20);
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return ctx->f[0]; };
    const auto dot = [&](uint32_t v, uint32_t pos) {
        return add_s(add_s(mul_s(g.ldf(v), g.ldf(pos)), mul_s(g.ldf(v + 4u), g.ldf(pos + 4u))),
                     mul_s(g.ldf(v + 8u), g.ldf(pos + 8u)));
    };
    const auto copy3 = [&](uint32_t to, uint32_t from) {
        const uint32_t x = g.ld32(from), y = g.ld32(from + 4u), z = g.ld32(from + 8u);
        g.st32(to, x);
        g.st32(to + 4u, y);
        g.st32(to + 8u, z);
    };
    const uint32_t reference = sp + 0x20u, plane = sp;
    const uint32_t a = g.ld32(pair), b = g.ld32(pair + 4u);
    const uint32_t typeA = g.ld32(g.ld32(a + 8u) + 0x5Cu), typeB = g.ld32(g.ld32(b + 8u) + 0x5Cu);
    setReg(ctx, 4, a);
    setReg(ctx, 9, b); // t1
    setReg(ctx, 5, typeA);
    setReg(ctx, 6, typeB);
    float gap;
    if (g.ld8(typeA + 0x39u) + g.ld8(typeB + 0x39u) == 0)
    {
        const uint32_t pa = g.ld32(a + 0x10u) + 0x30u, pb = g.ld32(b + 0x10u) + 0x30u;
        g.stf(normal, sub_s(g.ldf(pa), g.ldf(pb)));
        g.stf(normal + 4u, sub_s(g.ldf(pa + 4u), g.ldf(pb + 4u)));
        g.stf(normal + 8u, sub_s(g.ldf(pa + 8u), g.ldf(pb + 8u)));
        setReg(ctx, 4, normal);
        setReg(ctx, 5, normal);
        gap = fn(0x2B4830u);
        g.stf(reference, dot(normal, g.ld32(g.ld32(pair + 4u) + 0x10u) + 0x30u));
    }
    else if (g.ld8(typeA + 0x38u) == 2u)
    {
        const uint32_t frameA = g.ld32(a + 0x10u);
        const float lowest = g.ldf(0x6B3B68u);
        copy3(plane, frameA + 0x20u);
        g.stf(plane + 0xCu, lowest);
        g.st32(plane + 0x10u, 0);
        const float offset = dot(plane, g.ld32(a + 0x10u) + 0x30u);
        ctx->f[20] = offset;
        ctx->f[21] = add_s(offset, lowest);
        setReg(ctx, 4, g.ld32(b + 8u));
        setReg(ctx, 5, g.ld32(b + 0x10u));
        setReg(ctx, 6, plane);
        setReg(ctx, 7, sp + 0x24u);
        setReg(ctx, 8, sp + 0x28u);
        fn(0x2AA0A8u);
        const float hi = g.ldf(sp + 0x28u), lo = g.ldf(sp + 0x24u);
        const float above = sub_s(ctx->f[21], hi);
        gap = sub_s(lo, offset);
        if (lt_s(gap, above))
        {
            g.stf(reference, hi);
            gap = above;
            copy3(normal, plane);
        }
        else
        {
            const float x = g.ldf(plane), y = g.ldf(plane + 4u), z = g.ldf(plane + 8u);
            g.stf(normal, neg_s(x));
            g.stf(normal + 4u, neg_s(y));
            g.stf(normal + 8u, neg_s(z));
            g.stf(reference, neg_s(lo));
        }
    }
    else if (g.ld8(typeB + 0x38u) == 2u)
    {
        const uint32_t frameB = g.ld32(b + 0x10u);
        copy3(plane, frameB + 0x20u);
        g.stf(plane + 0xCu, g.ldf(0x6B3B68u));
        setReg(ctx, 4, g.ld32(a + 8u));
        setReg(ctx, 5, g.ld32(a + 0x10u));
        setReg(ctx, 6, plane);
        setReg(ctx, 7, sp + 0x2Cu);
        setReg(ctx, 8, sp + 0x30u);
        g.st32(plane + 0x10u, 0);
        fn(0x2AA0A8u);
        const float x = g.ldf(plane), y = g.ldf(plane + 4u), z = g.ldf(plane + 8u);
        const float offset = dot(plane, g.ld32(g.ld32(pair + 4u) + 0x10u) + 0x30u);
        const float far = add_s(offset, g.ldf(plane + 0xCu)), near = add_s(offset, g.ldf(plane + 0x10u));
        const float lo = g.ldf(sp + 0x2Cu), hi = g.ldf(sp + 0x30u);
        gap = sub_s(far, hi);
        const float below = sub_s(lo, near);
        if (lt_s(gap, below))
        {
            g.stf(reference, near);
            gap = below;
            copy3(normal, plane);
        }
        else
        {
            g.stf(normal, neg_s(x));
            g.stf(normal + 4u, neg_s(y));
            g.stf(normal + 8u, neg_s(z));
            g.stf(reference, neg_s(far));
        }
    }
    else
    {
        setReg(ctx, 4, pair);
        setReg(ctx, 5, normal);
        setReg(ctx, 6, reference);
        gap = fn(0x2CC3E8u);
    }
    const float ra_ = g.ldf(g.ld32(g.ld32(pair) + 8u) + 0x4Cu), rb = g.ldf(g.ld32(g.ld32(pair + 4u) + 8u) + 0x4Cu);
    float f0 = sub_s(sub_s(gap, ra_), rb);
    g.stf(distOut, f0);
    if (!lt_s(margin, f0))
    {
        f0 = mul_s(add_s(sub_s(rb, ra_), gap), 0.5f);
        g.stf(depthOut, add_s(g.ldf(reference), f0));
    }
    ctx->f[0] = f0;
    std::memcpy(&ctx->r[16], saved, 8 * sizeof(uint64_t));
    setReg64(ctx, 31, ra);
    ctx->f[22] = g.ldf(sp + 0xA0u);
    ctx->f[21] = g.ldf(sp + 0x98u);
    ctx->f[20] = g.ldf(sp + 0x90u);
    setReg(ctx, 2, 1);
    retVoid(ctx);
}
