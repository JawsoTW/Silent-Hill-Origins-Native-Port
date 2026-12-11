// 0x2CCF40 ClipPolygonPair(a, countA, b, countB, n, distOut, flagAOut, flagBOut; f12 slack, f13 d; stack: side, points)
// collects the contact points of two convex polygons (vertices 0x10 apart) that lie against the plane n . x = d into
// points (16 bytes each, through AddPlanePoint 0x2CCD68(&count, points, p, n; f12 d), at most countA + countB of them)
// and returns how many. side is the contact record: +0 A's side plane (normal, d +0xC), +0x80 B's (+0x8C), the
// halfwords +0x7C / +0xFC (bit 5: keep the separation).
//   No vertices on one side: the other polygon's vertices dropped onto the plane (p + n * (d - n . p)), and their
//   count (none on both sides: 0).
//   One vertex against one, two (a segment: the nearest point, flag 1 strictly inside) or more (0x2CBC70: 2 = inside,
//   the vertex goes in and that is all; 1 = on edge *edgeOut); one segment against another (0x2CBFC0 with ranges
//   [0, 1], flags for parameters off the ends); otherwise both outlines are walked together (2 * (countA + countB) +
//   1 steps at most): each step takes the nearest points of the current edges (the nearest kept, unless only the new
//   pair overlaps along a span), and when the edges cross inside both (|cross| >= 1e-6, -1e-6 < t < 1.0000x) the
//   crossing goes in; the walk moves along A or B by the signs of the three triple products, adding the vertex it
//   reaches when it is the inside one. With nothing found after a full turn, all of A or all of B goes in when the
//   other side was never outside, or the nearest points are used (none: 0).
//   With no points yet the separation is used: when *distOut >= 0 and the squared distance is above 1e-6 (and neither
//   halfword has bit 5), *distOut = the distance, n = the unit separation, d = n . (B's point) + (slack + dist) / 2;
//   B's point goes in, and a second one along B's edge when the segments overlap (both flags then 1). The side
//   planes are A's edge turned around n (cross(cross(e, n), e), 0x2B4830 to unit length) or n itself, A's one
//   negated, through the nearest points.
// Each dot is (x0*y0 + x1*y1) + x2*y2. The walk keeps its state on the frame as the game does, and the registers
// the calls see (t3, f13-f15, a2) and f0 are left as the game leaves them.
// 0x2F0-byte frame: A's edge +0, B's edge +0x10, the nearest points +0x20 / +0x30, their difference +0x40, the walk
// +0x70.. (edges, triple-product vectors, its nearest points), the cross +0xF0, the turned edges +0x100 / +0x110,
// edge / count / parameters +0x120..+0x140, the arguments +0x144..+0x160, the walk's state +0x164..+0x1B4, t3 / t4 /
// t5 +0x1C0..+0x1E0, ra +0x1F0, fp / s7..s0 +0x200..+0x280, f20..f31 +0x290..+0x2E8.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
#include <array>

PS2X_DECOMP(0x2CCF40, ClipPolygonPair, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a64 = reg64(ctx, 4), b64 = reg64(ctx, 6), n64 = reg64(ctx, 8); // s3, s4, s2 (whole registers)
    const uint32_t a = reg(ctx, 4), countA = reg(ctx, 5), b = reg(ctx, 6), countB = reg(ctx, 7), n = reg(ctx, 8);
    Frame f(ctx, 0x2F0);
    const uint32_t sp = f.at(0);
    // saves: s0..s7 and fp (quadwords), ra, f20..f31
    const int slotOf[9] = {0x280, 0x270, 0x260, 0x250, 0x240, 0x230, 0x220, 0x210, 0x200}; // s0..s7, fp
    for (int i = 0; i < 9; ++i)
    {
        const int r = i < 8 ? 16 + i : 30;
        uint64_t q[2];
        std::memcpy(q, &ctx->r[r], sizeof q);
        g.st64(sp + slotOf[i], q[0]);
        g.st64(sp + slotOf[i] + 8u, q[1]);
    }
    g.st64(sp + 0x1F0u, reg64(ctx, 31));
    for (int k = 20; k <= 31; ++k)
        g.stf(sp + 0x290u + (k - 20) * 8u, ctx->f[k]);
    const uint32_t side = g.ld32(sp + 0x2F0u), points = g.ld32(sp + 0x2F8u);
    const auto upper = [&](int r) { uint64_t q[2]; std::memcpy(q, &ctx->r[r], sizeof q); return q[1]; };
    const uint64_t hi11 = upper(11), hi12 = upper(12), hi13 = upper(13); // (no call changes the upper halves)
    const auto sq = [&](uint32_t at, uint32_t low, uint64_t hi) { // sq of t3 / t4 / t5 (a 32-bit value, sign-extended)
        g.st64(sp + at, sext(low));
        g.st64(sp + at + 8u, hi);
    };
    const auto keepPoints = [&]() { sq(0x1E0u, points, hi13); };

    // the frame's named slots
    constexpr uint32_t kEdgeA = 0x0, kEdgeB = 0x10, kNearA = 0x20, kNearB = 0x30, kDiff = 0x40;
    constexpr uint32_t kCount = 0x124, kD = 0x150, kCap = 0x160, kBest = 0x164;
    g.st32(sp + 0x144u, countA);
    g.st32(sp + 0x148u, countB);
    g.st32(sp + kCap, countA + countB);
    g.stf(sp + 0x14Cu, ctx->f[12]);
    g.stf(sp + kD, ctx->f[13]);
    g.st32(sp + 0x154u, reg(ctx, 9));
    g.st32(sp + 0x158u, reg(ctx, 10));
    g.st32(sp + 0x15Cu, reg(ctx, 11));
    g.st32(sp + 0x168u, 0);
    g.st32(sp + kCount, 0);

    const auto ldv = [&](uint32_t p, uint32_t c) { return g.ldf(p + c * 4u); };
    const auto copy12 = [&](uint32_t to, uint32_t from) {
        for (uint32_t c = 0; c < 3; ++c)
            g.st32(to + c * 4u, g.ld32(from + c * 4u));
    };
    const auto vertex = [&](uint32_t poly, uint32_t i) { return poly + (i << 4); };
    // the index after i, wrapping past last (as the game: the sign of i - last)
    const auto after = [](uint32_t i, uint32_t last) {
        return static_cast<int32_t>(i - last) < 0 ? i + 1u : 0u;
    };
    const auto lessThanCap = [&]() { return g.ld32(sp + kCount) < g.ld32(sp + kCap); };
    const auto addPoint = [&](uint32_t p) { // AddPlanePoint(&count, points, p, n; f12 d); its v0
        setReg(ctx, 4, sp + kCount);
        setReg(ctx, 5, points);
        setReg(ctx, 6, p);
        setReg64(ctx, 7, n64);
        call(rdram, ctx, runtime, 0x2CCD68u);
        return reg(ctx, 2);
    };
    const auto finish = [&](uint32_t result) {
        for (int i = 0; i < 9; ++i)
        {
            const int r = i < 8 ? 16 + i : 30;
            const uint64_t q[2] = {g.ld64(sp + slotOf[i]), g.ld64(sp + slotOf[i] + 8u)};
            std::memcpy(&ctx->r[r], q, sizeof q);
        }
        setReg64(ctx, 31, g.ld64(sp + 0x1F0u));
        for (int k = 20; k <= 31; ++k)
            ctx->f[k] = g.ldf(sp + 0x290u + (k - 20) * 8u);
        setReg(ctx, 2, result);
        retVoid(ctx);
    };
    // count elements through the game's loop, two at a time (exactly count for a count below 0x80000000)
    const auto unrolled = [&](uint32_t count, const auto &body) {
        uint32_t k = 0;
        if (static_cast<int32_t>(count) <= 0 || (count & 1u) != 0)
        {
            body(k++);
            if (!(k < count))
                return;
        }
        do
        {
            body(k++);
            body(k++);
        } while (k < count);
    };
    // the polygon's vertices dropped onto the plane into points; f0 as the game leaves it
    const auto project = [&](uint32_t poly, uint32_t count) {
        unrolled(count, [&](uint32_t k) {
            const uint32_t p = poly + k * 0x10u, q = points + k * 0x10u;
            const float x = ldv(p, 0);
            const float along = add_s(add_s(mul_s(x, ldv(n, 0)), mul_s(ldv(p, 1), ldv(n, 1))), mul_s(ldv(p, 2), ldv(n, 2)));
            const float t = sub_s(g.ldf(sp + kD), along);
            g.stf(q, add_s(x, mul_s(ldv(n, 0), t)));
            g.stf(q + 4u, add_s(ldv(p, 1), mul_s(ldv(n, 1), t)));
            const float z = mul_s(ldv(n, 2), t);
            g.stf(q + 8u, add_s(ldv(p, 2), z));
            ctx->f[0] = z;
        });
    };
    // the point of segment (v0, v1) nearest p: edge at e, p - v0 at w, the point at to; 1 when strictly inside
    const auto nearOnSegment = [&](uint32_t poly, uint32_t p, uint32_t e, uint32_t w, uint32_t to) {
        const uint32_t v0 = poly, v1 = poly + 0x10u;
        const float ex = sub_s(ldv(v1, 0), ldv(v0, 0)), ey = sub_s(ldv(v1, 1), ldv(v0, 1)), ez = sub_s(ldv(v1, 2), ldv(v0, 2));
        g.stf(e, ex);
        g.stf(e + 4u, ey);
        g.stf(e + 8u, ez);
        const float len = add_s(add_s(mul_s(ex, ex), mul_s(ey, ey)), mul_s(ez, ez));
        const float wx = sub_s(ldv(p, 0), ldv(v0, 0)), wy = sub_s(ldv(p, 1), ldv(v0, 1)), wz = sub_s(ldv(p, 2), ldv(v0, 2));
        g.stf(w, wx);
        g.stf(w + 4u, wy);
        g.stf(w + 8u, wz);
        const float t = add_s(add_s(mul_s(ex, wx), mul_s(ey, wy)), mul_s(ez, wz));
        float s;
        uint32_t inside = 0;
        if (le_s(t, 0.0f))
            s = 0.0f;
        else if (le_s(len, t))
            s = 1.0f;
        else
        {
            s = div_s(t, len);
            inside = 1;
        }
        const float x = add_s(ldv(v0, 0), mul_s(g.ldf(e), s)), y = add_s(ldv(v0, 1), mul_s(g.ldf(e + 4u), s));
        const float z = add_s(ldv(v0, 2), mul_s(g.ldf(e + 8u), s));
        g.stf(to, x);
        g.stf(to + 4u, y);
        g.stf(to + 8u, z);
        return inside;
    };
    // ClosestPointOnPolygon(poly, count, n, p, to, edgeOut)
    const auto onPolygon = [&](uint64_t poly, uint32_t count, uint64_t p, uint32_t to, uint32_t edgeOut) {
        setReg64(ctx, 4, poly);
        setReg(ctx, 5, count);
        setReg64(ctx, 6, n64);
        setReg64(ctx, 7, p);
        setReg(ctx, 8, to);
        setReg(ctx, 9, edgeOut);
        keepPoints();
        call(rdram, ctx, runtime, 0x2CBC70u);
        return reg(ctx, 2);
    };
    // the edge from vertex i to the next one, at e
    const auto edgeAt = [&](uint32_t poly, uint32_t i, uint32_t last, uint32_t e) {
        const uint32_t p = vertex(poly, i), q = vertex(poly, after(i, last));
        g.stf(e + 8u, sub_s(ldv(q, 2), ldv(p, 2)));
        g.stf(e, sub_s(ldv(q, 0), ldv(p, 0)));
        g.stf(e + 4u, sub_s(ldv(q, 1), ldv(p, 1)));
    };
    // from - to at kDiff, and its squared length as the best
    const auto separation = [&](uint32_t from, uint32_t to) {
        const float dx = sub_s(ldv(from, 0), ldv(to, 0)), dy = sub_s(ldv(from, 1), ldv(to, 1)), dz = sub_s(ldv(from, 2), ldv(to, 2));
        g.stf(sp + kDiff, dx);
        g.stf(sp + kDiff + 4u, dy);
        g.stf(sp + kDiff + 8u, dz);
        return std::array<float, 3>{dx, dy, dz};
    };
    const auto lengthSq = [](const std::array<float, 3> &v) {
        return add_s(add_s(mul_s(v[0], v[0]), mul_s(v[1], v[1])), mul_s(v[2], v[2]));
    };

    if (countA == 0)
    {
        if (countB != 0)
            project(b, countB);
        return finish(countB);
    }
    if (countB == 0)
    {
        project(a, countA);
        return finish(countA);
    }
    if (countA == 1)
    {
        g.st32(g.ld32(sp + 0x158u), 0);
        if (countB == 1)
        {
            copy12(sp + kNearB, b);
            g.st32(g.ld32(sp + 0x15Cu), 0);
        }
        else if (countB == 2)
            g.st32(g.ld32(sp + 0x15Cu), nearOnSegment(b, a, sp + kEdgeB, sp + 0x50u, sp + kNearB));
        else
        {
            const uint32_t where = onPolygon(b64, countB, a64, sp + kNearB, sp + 0x120u);
            g.st32(g.ld32(sp + 0x15Cu), where);
            if (where == 2u) // inside: that point alone
            {
                ctx->f[12] = g.ldf(sp + kD);
                if (lessThanCap())
                    addPoint(sp + kNearB);
                return finish(g.ld32(sp + kCount));
            }
            if (where == 1u)
                edgeAt(b, g.ld32(sp + 0x120u), countB - 1u, sp + kEdgeB);
        }
        g.st32(sp + 0x134u, 0);
        const auto d = separation(a, sp + kNearB);
        copy12(sp + kNearA, a);
        setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(a + 4u)) << 32 | g.ld32(a)); // (a2: the copy's first 8 bytes)
        g.stf(sp + kBest, lengthSq(d));
    }
    else if (countB == 1)
    {
        g.st32(g.ld32(sp + 0x15Cu), 0);
        setReg(ctx, 6, countA); // (a2 as the game leaves it)
        if (countA == 2)
            g.st32(g.ld32(sp + 0x158u), nearOnSegment(a, b, sp + kEdgeA, sp + 0x60u, sp + kNearA));
        else
        {
            const uint32_t where = onPolygon(a64, countA, b64, sp + kNearA, sp + 0x128u);
            g.st32(g.ld32(sp + 0x158u), where);
            if (where == 2u)
            {
                ctx->f[12] = g.ldf(sp + kD);
                if (lessThanCap())
                    addPoint(sp + kNearA);
                return finish(g.ld32(sp + kCount));
            }
            if (where == 1u)
            {
                setReg(ctx, 6, countA);
                edgeAt(a, g.ld32(sp + 0x128u), countA - 1u, sp + kEdgeA);
            }
        }
        g.st32(sp + 0x134u, 0);
        const auto d = separation(sp + kNearA, b);
        copy12(sp + kNearB, b);
        g.stf(sp + kBest, lengthSq(d));
    }
    else if (countA + countB < 5u) // two segments
    {
        for (uint32_t c = 0; c < 3; ++c)
            g.stf(sp + kEdgeA + c * 4u, sub_s(ldv(a + 0x10u, c), ldv(a, c)));
        for (uint32_t c = 0; c < 3; ++c)
            g.stf(sp + kEdgeB + c * 4u, sub_s(ldv(b + 0x10u, c), ldv(b, c)));
        ctx->f[12] = 0.0f;
        ctx->f[13] = 1.0f;
        ctx->f[14] = 0.0f;
        ctx->f[15] = 1.0f;
        setReg64(ctx, 4, b64);
        setReg(ctx, 5, sp + kEdgeB);
        setReg64(ctx, 6, a64);
        setReg(ctx, 7, sp + kEdgeA);
        setReg(ctx, 8, sp + 0x12Cu);
        setReg(ctx, 9, sp + 0x130u);
        setReg(ctx, 10, sp + 0x134u);
        keepPoints();
        call(rdram, ctx, runtime, 0x2CBFC0u);
        const float sA = g.ldf(sp + 0x130u), sB = g.ldf(sp + 0x12Cu);
        float pa[3], pb[3];
        for (uint32_t c = 0; c < 3; ++c)
            pa[c] = add_s(ldv(a, c), mul_s(g.ldf(sp + kEdgeA + c * 4u), sA));
        for (uint32_t c = 0; c < 3; ++c)
            g.stf(sp + kNearA + c * 4u, pa[c]);
        for (uint32_t c = 0; c < 3; ++c)
            pb[c] = add_s(ldv(b, c), mul_s(g.ldf(sp + kEdgeB + c * 4u), sB));
        for (uint32_t c = 0; c < 3; ++c)
            g.stf(sp + kNearB + c * 4u, pb[c]);
        const std::array<float, 3> d{sub_s(pa[0], pb[0]), sub_s(pa[1], pb[1]), sub_s(pa[2], pb[2])};
        for (uint32_t c = 0; c < 3; ++c)
            g.stf(sp + kDiff + c * 4u, d[c]);
        setReg(ctx, 6, g.ld32(sp + 0x158u)); // (a2 as the game leaves it)
        g.st32(g.ld32(sp + 0x158u), eq_s(mul_s(sA, sA), sA) ? 0u : 1u);
        g.st32(g.ld32(sp + 0x15Cu), eq_s(mul_s(sB, sB), sB) ? 0u : 1u);
        g.stf(sp + kBest, lengthSq(d));
    }
    else // walk both outlines
    {
        // walk state on the frame
        constexpr uint32_t kBestI = 0x168, kSteps = 0x16C, kI = 0x170, kJ = 0x174, kINext = 0x178, kJNext = 0x17C;
        constexpr uint32_t kAOut = 0x180, kBOut = 0x184, kBestJ = 0x188, kLastA = 0x18C, kLastB = 0x190;
        constexpr uint32_t kBestSA = 0x194, kBestSB = 0x198, kBestFA = 0x19C, kBestFB = 0x1A0;
        constexpr uint32_t kEA = 0x70, kEB = 0x80;
        g.st32(sp + kBestSB, 0);
        uint32_t walk = 0; // fp: 1 moves along A, 2 along B, 0 the first step
        g.stf(sp + kBest, g.ldf(0x6B3B64u)); // FLT_MAX
        const uint32_t steps = g.ld32(sp + kCap) << 1;
        g.st32(sp + kBestJ, 0);
        uint32_t inside = 0; // t4: 1 A's vertex, 2 B's, 0 neither
        g.st32(sp + kBestSA, 0);
        g.st32(sp + kJ, 0);
        g.st32(sp + kI, 0);
        g.st32(sp + kJNext, 1);
        g.st32(sp + kINext, 1);
        g.st32(sp + kLastB, 0);
        g.st32(sp + kLastA, 0);
        g.st32(sp + kBOut, 0);
        g.st32(sp + kAOut, 0);
        g.st32(sp + 0x134u, 0);
        g.st32(sp + kBestFB, 0);
        g.st32(sp + kBestFA, 0);
        g.st32(sp + kSteps, steps);
        if (steps != 0xFFFFFFFFu)
        {
            g.st32(sp + 0x1A4u, 0xFFFFFFFFu);
            g.st32(sp + 0x1B0u, g.ld32(sp + 0x144u) - 1u);
            g.st32(sp + 0x1B4u, g.ld32(sp + 0x148u) - 1u);
            do
            {
                const uint32_t iNext = g.ld32(sp + kINext), i = g.ld32(sp + kI);
                const uint32_t ai = vertex(a, i), an = vertex(a, iNext);
                if (walk != 2u)
                {
                    g.stf(sp + kEA + 8u, sub_s(ldv(an, 2), ldv(ai, 2)));
                    g.stf(sp + kEA, sub_s(ldv(an, 0), ldv(ai, 0)));
                    g.stf(sp + kEA + 4u, sub_s(ldv(an, 1), ldv(ai, 1)));
                }
                const uint32_t jNext = g.ld32(sp + kJNext), j = g.ld32(sp + kJ);
                const uint32_t bj = vertex(b, j), bn = vertex(b, jNext);
                if (walk != 1u)
                {
                    g.stf(sp + kEB + 8u, sub_s(ldv(bn, 2), ldv(bj, 2)));
                    g.stf(sp + kEB, sub_s(ldv(bn, 0), ldv(bj, 0)));
                    g.stf(sp + kEB + 4u, sub_s(ldv(bn, 1), ldv(bj, 1)));
                }
                // the nearest points of the two edges
                ctx->f[12] = 0.0f;
                ctx->f[13] = 1.0f;
                ctx->f[14] = 0.0f;
                ctx->f[15] = 1.0f;
                setReg(ctx, 4, bj);
                setReg(ctx, 5, sp + kEB);
                setReg(ctx, 6, ai);
                setReg(ctx, 7, sp + kEA);
                setReg(ctx, 8, sp + 0x138u);
                setReg(ctx, 9, sp + 0x13Cu);
                setReg(ctx, 10, sp + 0x140u);
                setReg(ctx, 11, iNext << 4);
                sq(0x1C0u, iNext << 4, hi11);
                sq(0x1D0u, inside, hi12);
                keepPoints();
                call(rdram, ctx, runtime, 0x2CBFC0u);
                const float sA = g.ldf(sp + 0x13Cu);
                float pa[3], pb[3];
                for (uint32_t c = 0; c < 3; ++c)
                {
                    pa[c] = add_s(ldv(ai, c), mul_s(g.ldf(sp + kEA + c * 4u), sA));
                    g.stf(sp + 0xB0u + c * 4u, pa[c]);
                }
                const float sB = g.ldf(sp + 0x138u);
                for (uint32_t c = 0; c < 3; ++c)
                {
                    pb[c] = add_s(ldv(bj, c), mul_s(g.ldf(sp + kEB + c * 4u), sB));
                    g.stf(sp + 0xC0u + c * 4u, pb[c]);
                }
                const std::array<float, 3> d{sub_s(pa[0], pb[0]), sub_s(pa[1], pb[1]), sub_s(pa[2], pb[2])};
                for (uint32_t c = 0; c < 3; ++c)
                    g.stf(sp + 0xD0u + c * 4u, d[c]);
                const float dist = lengthSq(d);
                setReg(ctx, 11, iNext << 4); // (t3 back from the frame)
                if (lt_s(dist, add_s(g.ldf(sp + kBest), g.ldf(reg(ctx, 28) - 0x7DB8u))))
                {
                    const float span = g.ldf(sp + 0x140u);
                    if (eq_s(g.ldf(sp + 0x134u), 0.0f) || !eq_s(span, 0.0f)) // a span is kept over a point
                    {
                        g.st32(sp + kBestFA, eq_s(mul_s(sA, sA), sA) ? 0u : 1u);
                        g.st32(sp + kBestFB, eq_s(mul_s(sB, sB), sB) ? 0u : 1u);
                        g.stf(sp + 0x134u, span);
                        g.stf(sp + kBestSA, sA);
                        copy12(sp + kDiff, sp + 0xD0u);
                        g.stf(sp + kBestSB, sB);
                        g.stf(sp + kBest, dist);
                        g.st32(sp + kBestI, g.ld32(sp + kI));
                        g.st32(sp + kBestJ, g.ld32(sp + kJ));
                    }
                }
                // the triple products: eA . (eB x n), eA . (u x n), eB . (w x n), u = B's next - A's vertex,
                // w = A's next - B's vertex
                g.stf(sp + 0x1ACu, ldv(ai, 2));
                g.stf(sp + 0x1A8u, ldv(ai, 1));
                const float aix = ldv(ai, 0);
                const float uz = sub_s(ldv(bn, 2), g.ldf(sp + 0x1ACu)), ux = sub_s(ldv(bn, 0), aix);
                const float uy = sub_s(ldv(bn, 1), g.ldf(sp + 0x1A8u));
                g.stf(sp + 0x98u, uz);
                g.stf(sp + 0x90u, ux);
                g.stf(sp + 0x94u, uy);
                const float bjz = ldv(bj, 2), bjx = ldv(bj, 0), bjy = ldv(bj, 1);
                const float wz = sub_s(ldv(an, 2), bjz), wx = sub_s(ldv(an, 0), bjx), wy = sub_s(ldv(an, 1), bjy);
                g.stf(sp + 0xA8u, wz);
                g.stf(sp + 0xA0u, wx);
                g.stf(sp + 0xA4u, wy);
                const float eBy = g.ldf(sp + kEB + 4u), nx = ldv(n, 0), nz = ldv(n, 2), ny = ldv(n, 1);
                const float eBz = g.ldf(sp + kEB + 8u), eBx = g.ldf(sp + kEB);
                const float eAx = g.ldf(sp + kEA), eAy = g.ldf(sp + kEA + 4u), eAz = g.ldf(sp + kEA + 8u);
                const float bnX = sub_s(mul_s(eBy, nz), mul_s(eBz, ny)), bnY = sub_s(mul_s(eBz, nx), mul_s(eBx, nz));
                const float bnZ = sub_s(mul_s(eBx, ny), mul_s(eBy, nx));
                const float unX = sub_s(mul_s(uy, nz), mul_s(uz, ny)), unY = sub_s(mul_s(uz, nx), mul_s(ux, nz));
                const float unZ = sub_s(mul_s(ux, ny), mul_s(uy, nx));
                const float wnX = sub_s(mul_s(wy, nz), mul_s(wz, ny)), wnY = sub_s(mul_s(wz, nx), mul_s(wx, nz));
                const float wnZ = sub_s(mul_s(wx, ny), mul_s(wy, nx));
                const float turn = add_s(add_s(mul_s(eAx, bnX), mul_s(eAy, bnY)), mul_s(eAz, bnZ)); // f30
                const float sideA = add_s(add_s(mul_s(eAx, unX), mul_s(eAy, unY)), mul_s(eAz, unZ)); // f21
                const float sideB = add_s(add_s(mul_s(eBx, wnX), mul_s(eBy, wnY)), mul_s(eBz, wnZ)); // f20
                ctx->f[13] = mul_s(eAy, unY);
                ctx->f[14] = mul_s(eBy, wnY);
                ctx->f[15] = mul_s(eBz, ny);
                bool crossed = false; // the edges' crossing went in
                if (walk != 0u &&
                    (le_s(mul_s(g.ldf(sp + kLastA), sideA), 0.0f) || le_s(mul_s(g.ldf(sp + kLastB), sideB), 0.0f)) &&
                    le_s(g.ldf(reg(ctx, 28) - 0x7DB4u), abs_s(turn)))
                {
                    const float inv = div_s(1.0f, turn);
                    const float qx = sub_s(aix, bjx), qy = sub_s(g.ldf(sp + 0x1A8u), bjy), qz = sub_s(g.ldf(sp + 0x1ACu), bjz);
                    g.stf(sp + 0xE0u, qx);
                    g.stf(sp + 0xE4u, qy);
                    g.stf(sp + 0xE8u, qz);
                    const float lo = g.ldf(reg(ctx, 28) - 0x7DB0u);
                    const float qnY = sub_s(mul_s(qz, nx), mul_s(qx, nz)), qnX = sub_s(mul_s(qy, nz), mul_s(qz, ny));
                    const float qnZ = sub_s(mul_s(qx, ny), mul_s(qy, nx));
                    const float tA = mul_s(add_s(add_s(mul_s(eBx, qnX), mul_s(eBy, qnY)), mul_s(eBz, qnZ)), inv);
                    const float tB = mul_s(add_s(add_s(mul_s(eAx, qnX), mul_s(eAy, qnY)), mul_s(eAz, qnZ)), inv);
                    if (lt_s(lo, tA))
                    {
                        const float hi = g.ldf(reg(ctx, 28) - 0x7DACu);
                        if (lt_s(tA, hi) && lt_s(lo, tB) && lt_s(tB, hi))
                        {
                            const float xz = add_s(g.ldf(sp + 0x1ACu), mul_s(eAz, tA));
                            g.stf(sp + 0xF8u, xz);
                            g.stf(sp + 0xF0u, add_s(aix, mul_s(eAx, tA)));
                            g.stf(sp + 0xF4u, add_s(g.ldf(sp + 0x1A8u), mul_s(eAy, tA)));
                            ctx->f[12] = g.ldf(sp + kD);
                            if (!lessThanCap())
                            {
                                ctx->f[0] = xz;
                                return finish(g.ld32(sp + kCount));
                            }
                            keepPoints();
                            if (addPoint(sp + 0xF0u) != 0)
                                return finish(g.ld32(sp + kCount));
                            crossed = true;
                        }
                    }
                }
                if (crossed)
                    inside = lt_s(turn, 0.0f) ? 1u : 2u;
                // which vertex is inside, and which outline moves on
                if (inside == 1u && lt_s(sideB, 0.0f) && lt_s(0.0f, sideA))
                    inside = 2;
                if (inside == 2u && lt_s(sideA, 0.0f) && lt_s(0.0f, sideB))
                    inside = 1;
                if (inside != 0u && lt_s(sideA, 0.0f) && lt_s(sideB, 0.0f))
                    inside = 0;
                if (lt_s(0.0f, turn))
                    walk = lt_s(0.0f, sideA) ? 1u : 2u;
                else
                    walk = lt_s(0.0f, sideB) ? 2u : 1u;
                if (eq_s(sideA, 0.0f) && eq_s(sideB, 0.0f))
                    walk = inside == 1u ? 2u : 1u;
                ctx->f[0] = 0.0f;
                const uint32_t moveTo = walk == 1u ? kI : kJ, moveNext = walk == 1u ? kINext : kJNext;
                const uint32_t to = g.ld32(sp + moveNext);
                g.st32(sp + moveTo, to);
                g.st32(sp + moveNext, after(to, g.ld32(sp + (walk == 1u ? 0x1B0u : 0x1B4u))));
                if (inside == walk) // the vertex reached is inside: it goes in
                {
                    if (!lessThanCap())
                        return finish(g.ld32(sp + kCount));
                    ctx->f[12] = g.ldf(sp + kD);
                    sq(0x1D0u, inside, hi12);
                    keepPoints();
                    if (addPoint(vertex(walk == 1u ? a : b, to)) != 0)
                        return finish(g.ld32(sp + kCount));
                    ctx->f[0] = 0.0f;
                }
                g.stf(sp + kLastA, sideA);
                g.stf(sp + kLastB, sideB);
                g.st32(sp + kAOut, g.ld32(sp + kAOut) | (le_s(sideA, 0.0f) ? 1u : 0u));
                g.st32(sp + kBOut, g.ld32(sp + kBOut) | (le_s(sideB, 0.0f) ? 1u : 0u));
                if (g.ld32(sp + kCount) == 0 && g.ld32(sp + kSteps) < g.ld32(sp + kCap)) // a full turn, nothing found
                {
                    const uint32_t aOut = g.ld32(sp + kAOut), bOut = g.ld32(sp + kBOut);
                    if ((bOut == 0) != (aOut == 0)) // one side never outside: all of the other polygon
                    {
                        const uint32_t poly = bOut == 0 ? a : b;
                        const uint32_t count = g.ld32(sp + (bOut == 0 ? 0x144u : 0x148u));
                        g.st32(sp + kCount, count);
                        if (count != 0)
                            project(poly, count);
                        return finish(g.ld32(sp + kCount));
                    }
                    ctx->f[0] = g.ldf(sp + kBest);
                    if (le_s(g.ldf(0x6B3B64u), g.ldf(sp + kBest))) // nothing near
                        return finish(0);
                    // the nearest points found
                    const uint32_t bi = g.ld32(sp + kBestI), bjj = g.ld32(sp + kBestJ);
                    setReg(ctx, 6, bjj); // (a2 as the game leaves it)
                    edgeAt(a, bi, g.ld32(sp + 0x1B0u), sp + kEdgeA);
                    edgeAt(b, bjj, g.ld32(sp + 0x1B4u), sp + kEdgeB);
                    const float bsa = g.ldf(sp + kBestSA), bsb = g.ldf(sp + kBestSB);
                    const uint32_t pa = vertex(a, bi), pb = vertex(b, bjj);
                    g.stf(sp + kNearA, add_s(ldv(pa, 0), mul_s(g.ldf(sp + kEdgeA), bsa)));
                    g.stf(sp + kNearA + 8u, add_s(ldv(pa, 2), mul_s(g.ldf(sp + kEdgeA + 8u), bsa)));
                    g.stf(sp + kNearA + 4u, add_s(ldv(pa, 1), mul_s(g.ldf(sp + kEdgeA + 4u), bsa)));
                    g.stf(sp + kNearB, add_s(ldv(pb, 0), mul_s(g.ldf(sp + kEdgeB), bsb)));
                    g.stf(sp + kNearB + 8u, add_s(ldv(pb, 2), mul_s(g.ldf(sp + kEdgeB + 8u), bsb)));
                    g.stf(sp + kNearB + 4u, add_s(ldv(pb, 1), mul_s(g.ldf(sp + kEdgeB + 4u), bsb)));
                    g.st32(g.ld32(sp + 0x158u), g.ld32(sp + kBestFA));
                    g.st32(g.ld32(sp + 0x15Cu), g.ld32(sp + kBestFB));
                    break;
                }
                g.st32(sp + kSteps, g.ld32(sp + kSteps) - 1u);
            } while (g.ld32(sp + kSteps) != g.ld32(sp + 0x1A4u));
        }
        if (g.ld32(sp + kCount) != 0)
            return finish(g.ld32(sp + kCount));
    }

    // no points: the separation, then the side planes
    const uint32_t distOut = g.ld32(sp + 0x154u);
    ctx->f[0] = 0.0f;
    if (le_s(0.0f, g.ldf(distOut)))
    {
        const float best = g.ldf(sp + kBest);
        const float tiny = g.ldf(reg(ctx, 28) - 0x7DA8u);
        ctx->f[0] = tiny;
        if (lt_s(tiny, best) && (g.ld16(side + 0x7Cu) & 0x20u) == 0 && (g.ld16(side + 0xFCu) & 0x20u) == 0)
        {
            const float inv = rsqrt_s(1.0f, best);
            g.stf(distOut, mul_s(inv, best));
            const float nx = mul_s(g.ldf(sp + kDiff), inv), ny = mul_s(g.ldf(sp + kDiff + 4u), inv);
            const float nz = mul_s(g.ldf(sp + kDiff + 8u), inv);
            g.stf(n, nx);
            g.stf(n + 4u, ny);
            g.stf(n + 8u, nz);
            const float along = add_s(add_s(mul_s(nx, g.ldf(sp + kNearB)), mul_s(ny, g.ldf(sp + kNearB + 4u))),
                                      mul_s(nz, g.ldf(sp + kNearB + 8u)));
            const float mid = mul_s(add_s(g.ldf(sp + 0x14Cu), g.ldf(distOut)), 0.5f);
            g.stf(sp + kD, add_s(along, mid));
            ctx->f[0] = mid;
        }
    }
    ctx->f[12] = g.ldf(sp + kD);
    if (lessThanCap())
    {
        keepPoints();
        addPoint(sp + kNearB);
    }
    ctx->f[0] = 0.0f;
    const float span = g.ldf(sp + 0x134u);
    if (lt_s(0.0f, span) && lessThanCap()) // the overlap's other end
    {
        float p[3];
        for (uint32_t c = 0; c < 3; ++c)
            p[c] = add_s(g.ldf(sp + kNearB + c * 4u), mul_s(g.ldf(sp + kEdgeB + c * 4u), span));
        for (uint32_t c = 0; c < 3; ++c)
            g.stf(sp + kNearB + c * 4u, p[c]);
        ctx->f[12] = g.ldf(sp + kD);
        addPoint(sp + kNearB);
        const uint32_t flagB = g.ld32(sp + 0x15Cu), flagA = g.ld32(sp + 0x158u);
        g.st32(flagB, 1);
        g.st32(flagA, 1);
        setReg(ctx, 5, flagB);
        setReg(ctx, 6, flagA);
    }
    // a side plane through the nearest point: the edge turned around n, or n
    const auto sidePlane = [&](uint32_t flag, uint32_t e, uint32_t turned, uint32_t to) {
        if (g.ld32(flag) == 0)
        {
            copy12(to, n);
            return;
        }
        const float nx = ldv(n, 0), ny = ldv(n, 1), nz = ldv(n, 2);
        const float ex = g.ldf(e), ey = g.ldf(e + 4u), ez = g.ldf(e + 8u);
        const float cx = sub_s(mul_s(ey, nz), mul_s(ez, ny)), cy = sub_s(mul_s(ez, nx), mul_s(ex, nz));
        const float cz = sub_s(mul_s(ex, ny), mul_s(ey, nx));
        g.stf(turned, cx);
        g.stf(turned + 4u, cy);
        g.stf(turned + 8u, cz);
        g.stf(to + 8u, sub_s(mul_s(cx, ey), mul_s(cy, ex)));
        g.stf(to + 4u, sub_s(mul_s(cz, ex), mul_s(cx, ez)));
        g.stf(to, sub_s(mul_s(cy, ez), mul_s(cz, ey)));
        setReg(ctx, 4, to);
        setReg(ctx, 5, to);
        call(rdram, ctx, runtime, 0x2B4830u);
    };
    sidePlane(g.ld32(sp + 0x158u), sp + kEdgeA, sp + 0x100u, side);
    {
        const float x = neg_s(g.ldf(side)), y = neg_s(g.ldf(side + 4u)), z = neg_s(g.ldf(side + 8u));
        g.stf(side, x);
        g.stf(side + 4u, y);
        g.stf(side + 8u, z);
        g.stf(side + 0xCu, add_s(add_s(mul_s(x, g.ldf(sp + kNearA)), mul_s(y, g.ldf(sp + kNearA + 4u))),
                                 mul_s(z, g.ldf(sp + kNearA + 8u))));
    }
    sidePlane(g.ld32(sp + 0x15Cu), sp + kEdgeB, sp + 0x110u, side + 0x80u);
    const float dB = add_s(add_s(mul_s(g.ldf(side + 0x80u), g.ldf(sp + kNearB)), mul_s(g.ldf(side + 0x84u), g.ldf(sp + kNearB + 4u))),
                           mul_s(g.ldf(side + 0x88u), g.ldf(sp + kNearB + 8u)));
    g.stf(side + 0x8Cu, dB);
    ctx->f[0] = dB;
    finish(g.ld32(sp + kCount));
}
