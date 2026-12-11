// 0x2CC3E8 FaceEdgeSeparation(pair, normalOut, refOut): the largest gap between the two objects of the pair (+0 A,
// +4 B; geometry +8 with its type record +0x5C, frame +0x10 with the position at +0x30) over their face normals and
// the cross products of their edges. Returns the gap in f0, the axis in normalOut and a reference distance in
// *refOut.
//   Each type record's method +0x1C(geometry, frame, faces, edges) lists the faces (0x14 each: normal, near +0xC,
//   far +0x10) and edge directions (0xC each); the type's +0x3A / +0x3C (16 bits) give the edge / face counts.
//   0x2AA0A8(geometry, frame, axis, &min, &max) gives an object's extent along an axis.
//   With no faces and no edge pairs at all, the axis is the direction between the positions with the first edge
//   taken out (of A's: B - A, else of B's: A - B), see below, and its gap is the larger of minA - maxB (reference maxB)
//   and minB - maxA (axis negated, reference -minB).
//   Otherwise *refOut = 0 and, starting from -FLT_MAX (0x6B3B60):
//     each face of A: d = face . A's position; above = d + near - maxB, below = minB - (d + far) (B's extent): the
//       larger (above when below < above: reference maxB, the face normal; otherwise -minB, the normal negated);
//     each face of B: d with B's position, above = d + near - maxA, below = minA - (d + far): below when above <
//       below (reference d + far, the normal), otherwise above (reference -(d + near), the normal negated);
//     each pair of edges whose cross product c has |c|^2 above 1e-6 (gp-0x7DC8): c / |c| (rsqrt), the gaps as for
//       the first axis;
//   an axis with a larger gap than the best so far becomes the best. If none beat -FLT_MAX, the first-axis rule with
//   A - B and B's first edge (threshold gp-0x7DC4).
//   Taking the edge e out: n = d - e * (d . e), normalized by 0x2B4830(n, n); unless |d . e| is above FLT_MIN and
//   the length / |d . e| is above the threshold (gp-0x7DD0 / -0x7DCC / -0x7DC4, 0.001), n is replaced by
//   0x2B48B8(n, e) and normalized again.
// refOut is kept at +0x164 and read back from there each time (an extent output next to it can reach it), and so
// are the saved registers.
// 0x230-byte frame: an axis +0 and +0x10, A's faces +0x20, B's +0x70, A's edges +0xC0, B's +0xF0, extents +0x120..
// +0x160, the reference +0x130, refOut +0x164, ra +0x170, fp, s7..s0 +0x180..+0x200, f20..f23 +0x210..+0x228.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2CC3E8, FaceEdgeSeparation, ps2x_decomp::Calls | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pair = reg(ctx, 4), normal = reg(ctx, 5);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x230);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[9] = {0x200, 0x1F0, 0x1E0, 0x1D0, 0x1C0, 0x1B0, 0x1A0, 0x190, 0x180}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x170u, reg64(ctx, 31));
    for (int i = 0; i < 4; ++i)
        g.stf(sp + 0x210u + i * 8u, ctx->f[20 + i]);
    g.st32(sp + 0x164u, reg(ctx, 6));
    const auto refOut = [&]() { return g.ld32(sp + 0x164u); };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg(ctx, 2); };
    const auto copy3 = [&](uint32_t to, uint32_t from) {
        const uint32_t x = g.ld32(from), y = g.ld32(from + 4u), z = g.ld32(from + 8u);
        g.st32(to, x);
        g.st32(to + 4u, y);
        g.st32(to + 8u, z);
    };
    const auto negate3 = [&](uint32_t to, uint32_t from) { // all three read first
        const float x = g.ldf(from), y = g.ldf(from + 4u), z = g.ldf(from + 8u);
        g.stf(to, neg_s(x));
        g.stf(to + 4u, neg_s(y));
        g.stf(to + 8u, neg_s(z));
    };
    const auto negateEach = [&](uint32_t to, uint32_t from) { // read and stored one at a time
        for (uint32_t k = 0; k < 3; ++k)
            g.stf(to + k * 4u, neg_s(g.ldf(from + k * 4u)));
    };
    const auto obj = [&](uint32_t k) { return g.ld32(pair + k * 4u); };
    // an object's extent along axis into min / max
    const auto extent = [&](uint32_t o, uint32_t axis, uint32_t min, uint32_t max) {
        setReg(ctx, 4, g.ld32(o + 8u));
        setReg(ctx, 5, g.ld32(o + 0x10u));
        setReg(ctx, 6, axis);
        setReg(ctx, 7, min);
        setReg(ctx, 8, max);
        fn(0x2AA0A8u);
    };
    const uint32_t facesA = sp + 0x20u, facesB = sp + 0x70u, edgesA = sp + 0xC0u, edgesB = sp + 0xF0u;
    const uint32_t reference = sp + 0x130u;

    const uint32_t a = obj(0), b = obj(1);
    const uint32_t geoA = g.ld32(a + 8u);
    const uint32_t typeA = g.ld32(geoA + 0x5Cu), typeB = g.ld32(g.ld32(b + 8u) + 0x5Cu);
    const uint32_t countsA = typeA + 0x38u, countsB = typeB + 0x38u;
    const uint32_t edgePairs = g.ld16(countsA + 2u) * g.ld16(countsB + 2u);
    const uint32_t total = g.ld16(countsA + 4u) + g.ld16(countsB + 4u) + edgePairs;
    setReg(ctx, 4, geoA);
    setReg(ctx, 5, g.ld32(a + 0x10u));
    setReg(ctx, 6, facesA);
    setReg(ctx, 7, edgesA);
    setReg(ctx, 8, edgePairs);             // t0
    setReg(ctx, 9, g.ld16(countsB + 4u)); // t1
    setReg(ctx, 10, typeA);                // t2
    fn(g.ld32(typeA + 0x1Cu));
    {
        const uint32_t ob = obj(1), geoB = g.ld32(ob + 8u);
        setReg(ctx, 4, geoB);
        setReg(ctx, 5, g.ld32(ob + 0x10u));
        setReg(ctx, 6, facesB);
        setReg(ctx, 7, edgesB);
        fn(g.ld32(g.ld32(geoB + 0x5Cu) + 0x1Cu));
    }

    // the axis from `from`'s position to... minus `to`'s, with the edge taken out (see above), into normal
    const auto edgeAxis = [&](uint32_t from, uint32_t to, uint32_t edge, uint32_t threshold) {
        const uint32_t p = g.ld32(from + 0x10u) + 0x30u, q = g.ld32(to + 0x10u) + 0x30u;
        const float dx = sub_s(g.ldf(p), g.ldf(q));
        g.stf(normal, dx);
        const float dy = sub_s(g.ldf(p + 4u), g.ldf(q + 4u));
        g.stf(normal + 4u, dy);
        const float dz = sub_s(g.ldf(p + 8u), g.ldf(q + 8u));
        const float ex = g.ldf(edge), ey = g.ldf(edge + 4u), ez = g.ldf(edge + 8u);
        const float t = neg_s(add_s(add_s(mul_s(dx, ex), mul_s(dy, ey)), mul_s(dz, ez)));
        g.stf(normal, add_s(dx, mul_s(ex, t)));
        g.stf(normal + 4u, add_s(dy, mul_s(ey, t)));
        g.stf(normal + 8u, add_s(dz, mul_s(ez, t)));
        setReg(ctx, 4, normal);
        setReg(ctx, 5, normal);
        call(rdram, ctx, runtime, 0x2B4830u);
        const float length = ctx->f[0], along = abs_s(t);
        if (lt_s(fbits(0x00800000u), along) && lt_s(g.ldf(threshold), div_s(length, along)))
            return;
        setReg(ctx, 4, normal);
        setReg(ctx, 5, edge);
        call(rdram, ctx, runtime, 0x2B48B8u);
        setReg(ctx, 4, normal);
        setReg(ctx, 5, normal);
        call(rdram, ctx, runtime, 0x2B4830u);
    };
    // the gap along normal (extents at out); returns it
    const auto axisGap = [&](uint32_t out) {
        extent(obj(0), normal, out, out + 4u);
        extent(obj(1), normal, out + 8u, out + 0xCu);
        const float maxB = g.ldf(out + 0xCu), minB = g.ldf(out + 8u);
        const float gapA = sub_s(g.ldf(out), maxB), gapB = sub_s(minB, g.ldf(out + 4u));
        if (lt_s(gapB, gapA))
        {
            g.stf(refOut(), maxB);
            return gapA;
        }
        negate3(normal, normal);
        g.stf(refOut(), neg_s(minB));
        return gapB;
    };

    float result;
    if (total == 0)
    {
        if (g.ld16(countsA + 2u) != 0)
            edgeAxis(obj(1), obj(0), edgesA, gp - 0x7DD0u);
        else
            edgeAxis(obj(0), obj(1), edgesB, gp - 0x7DCCu);
        result = axisGap(sp + 0x120u);
    }
    else
    {
        g.st32(refOut(), 0);
        float best = g.ldf(0x6B3B60u); // -FLT_MAX
        const uint32_t axis = sp;
        const auto offer = [&](float gap, uint32_t from) {
            if (!lt_s(best, gap))
                return;
            best = gap;
            g.stf(refOut(), g.ldf(reference));
            copy3(normal, from);
        };
        for (uint32_t i = 0; i < g.ld16(countsA + 4u); ++i)
        {
            const uint32_t face = facesA + i * 0x14u;
            const uint32_t pos = g.ld32(obj(0) + 0x10u) + 0x30u;
            const float d = add_s(add_s(mul_s(g.ldf(face), g.ldf(pos)), mul_s(g.ldf(face + 4u), g.ldf(pos + 4u))),
                                  mul_s(g.ldf(face + 8u), g.ldf(pos + 8u)));
            const float nearSide = add_s(d, g.ldf(face + 0xCu));
            const float farSide = add_s(d, g.ldf(face + 0x10u));
            extent(obj(1), face, sp + 0x134u, sp + 0x138u);
            const float maxB = g.ldf(sp + 0x138u), minB = g.ldf(sp + 0x134u);
            const float above = sub_s(nearSide, maxB), below = sub_s(minB, farSide);
            float gap;
            if (lt_s(below, above))
            {
                g.stf(reference, maxB);
                gap = above;
                copy3(axis, face);
            }
            else
            {
                negateEach(axis, face);
                g.stf(reference, neg_s(minB));
                gap = below;
            }
            offer(gap, axis);
        }
        for (uint32_t j = 0; j < g.ld16(countsB + 4u); ++j)
        {
            const uint32_t face = facesB + j * 0x14u;
            extent(obj(0), face, sp + 0x13Cu, sp + 0x140u);
            const uint32_t pos = g.ld32(obj(1) + 0x10u) + 0x30u;
            const float d = add_s(add_s(mul_s(g.ldf(face), g.ldf(pos)), mul_s(g.ldf(face + 4u), g.ldf(pos + 4u))),
                                  mul_s(g.ldf(face + 8u), g.ldf(pos + 8u)));
            const float nearSide = add_s(d, g.ldf(face + 0xCu)), farSide = add_s(d, g.ldf(face + 0x10u));
            const float above = sub_s(nearSide, g.ldf(sp + 0x140u)), below = sub_s(g.ldf(sp + 0x13Cu), farSide);
            float gap;
            if (lt_s(above, below))
            {
                g.stf(reference, farSide);
                copy3(axis, face);
                gap = below;
            }
            else
            {
                negateEach(axis, face);
                g.stf(reference, neg_s(nearSide));
                gap = above;
            }
            offer(gap, axis);
        }
        const uint32_t cross = sp + 0x10u;
        for (uint32_t i = 0; i < g.ld16(countsA + 2u); ++i)
        {
            if (g.ld16(countsB + 2u) == 0)
                continue;
            const float tiny = g.ldf(gp - 0x7DC8u);
            const uint32_t ea = edgesA + i * 0xCu;
            for (uint32_t j = 0; j < g.ld16(countsB + 2u); ++j)
            {
                const uint32_t eb = edgesB + j * 0xCu;
                const float cx = sub_s(mul_s(g.ldf(ea + 4u), g.ldf(eb + 8u)), mul_s(g.ldf(ea + 8u), g.ldf(eb + 4u)));
                g.stf(cross, cx);
                const float cy = sub_s(mul_s(g.ldf(ea + 8u), g.ldf(eb)), mul_s(g.ldf(ea), g.ldf(eb + 8u)));
                g.stf(cross + 4u, cy);
                const float cz = sub_s(mul_s(g.ldf(ea), g.ldf(eb + 4u)), mul_s(g.ldf(ea + 4u), g.ldf(eb)));
                const float length2 = add_s(add_s(mul_s(cx, cx), mul_s(cy, cy)), mul_s(cz, cz));
                g.stf(cross + 8u, cz);
                if (!lt_s(tiny, length2))
                    continue;
                const float r = rsqrt_s(1.0f, length2);
                g.stf(cross, mul_s(cx, r));
                g.stf(cross + 8u, mul_s(cz, r));
                g.stf(cross + 4u, mul_s(cy, r));
                extent(obj(0), cross, sp + 0x144u, sp + 0x148u);
                extent(obj(1), cross, sp + 0x14Cu, sp + 0x150u);
                const float maxB = g.ldf(sp + 0x150u), minB = g.ldf(sp + 0x14Cu);
                const float gapA = sub_s(g.ldf(sp + 0x144u), maxB), gapB = sub_s(minB, g.ldf(sp + 0x148u));
                float gap;
                if (lt_s(gapB, gapA))
                {
                    g.stf(reference, maxB);
                    gap = gapA;
                }
                else
                {
                    negate3(cross, cross);
                    g.stf(reference, neg_s(minB));
                    gap = gapB;
                }
                offer(gap, cross);
            }
        }
        if (lt_s(g.ldf(0x6B3B60u), best))
            result = best;
        else
        {
            edgeAxis(obj(0), obj(1), edgesB, gp - 0x7DC4u);
            result = axisGap(sp + 0x154u);
        }
    }

    ctx->f[0] = result;
    for (int i = 0; i < 9; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 31, g.ld64(sp + 0x170u));
    for (int i = 0; i < 4; ++i)
        ctx->f[20 + i] = g.ldf(sp + 0x210u + i * 8u);
    retVoid(ctx);
}
