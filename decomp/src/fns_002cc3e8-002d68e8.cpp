// Hand-written game functions 0x2CC3E8 to 0x2D68E8 (75 functions), in address order.
// Each function keeps its code as written, under a "// ===== address name =====" line, inside its own
// namespace so names local to one function cannot clash with another. The main source tree keeps one
// file per function; this file was put together for the GitHub copy by tools/merge_decomp.py.
//
// Contents:
//   0x2CC3E8 FaceEdgeSeparation
//   0x2CCD68 AddPlanePoint2CCD68
//   0x2CCF40 ClipPolygonPair
//   0x2CE908 PairSeparation
//   0x2CEC78 HitTestAndReact2CE908
//   0x2CECF8 MeshPairSupport
//   0x2CFDA0 PairSupportPoint
//   0x2CFF40 GjkDistance
//   0x2D0320 FindSeparatingAxis
//   0x2D0D30 FindPairContact
//   0x2D1230 HitTestAndReact2D0D30
//   0x2D12B0 QueryAtomsInBox
//   0x2D1870 PackCollisionMesh
//   0x2D1D10 UnpackCollisionMesh
//   0x2D2588 ReleaseEffectData
//   0x2D2698 GetDataFields
//   0x2D26B0 ForwardData2D12B0
//   0x2D26D0 GetData3C
//   0x2D2700 GetEffectBoundsA
//   0x2D27C0 GetTransformedPair
//   0x2D2810 ReturnThirdArg2D2810
//   0x2D2818 ReturnFalse2D2818
//   0x2D2820 ReturnFalse2D2820
//   0x2D2828 ReturnFalse2D2828
//   0x2D2830 GetEffectRadius
//   0x2D2908 ReturnFalse2D2908
//   0x2D2910 CollectBoxPairs
//   0x2D2BB0 FillNodeLists2D2BB0
//   0x2D2E08 BeginAndRunEffect
//   0x2D2EA0 TriangleBoundingSphere
//   0x2D3020 TriangleBounds
//   0x2D3460 TriangleContact
//   0x2D38F0 TransformTriangleEdges
//   0x2D3C50 SweepToSegment2D3C50
//   0x2D3E88 SameSideOfEdge
//   0x2D3F90 SweepTriangle
//   0x2D4498 ReturnTrue2D4498
//   0x2D44A8 GetMember30
//   0x2D44B0 GetEffectSwingTerms
//   0x2D4550 PickBoxCorner
//   0x2D4648 GetBoxExtentAlong
//   0x2D4768 ReturnZeroFloat2D4768
//   0x2D4778 LoadVu0CollisionData
//   0x2D4A70 ShapeBoxVU0_2D4A70
//   0x2D4AF0 ShapeBoxInFrameVU0_2D4AF0
//   0x2D4BE8 CopyPairToScratchpad
//   0x2D4ED8 RunVU0C08_2D4ED8
//   0x2D4EE8 RunVU0Zero_2D4EE8
//   0x2D4F08 RunVU0C58_2D4F08
//   0x2D4F20 CarveTable2D4F20
//   0x2D50D8 BuildEdgeHashTable
//   0x2D5388 LinkEdges2D5388
//   0x2D5570 PoolSize2D5570
//   0x2D5608 ScratchAlloc
//   0x2D5678 FrameAlloc
//   0x2D56E0 SetGpWord74F4To70000000
//   0x2D56F0 SetListenerObject
//   0x2D5790 TransformSymmetric3x3
//   0x2D5A30 CombineBodyInertia
//   0x2D6060 CallField402D68E8Return1
//   0x2D6080 ConstructWithVtable6AED28
//   0x2D60D0 SetChild40
//   0x2D6120 GetField40
//   0x2D6128 GetBounds30
//   0x2D6180 GetEffectBoundsB
//   0x2D6240 GetTransformedPair10
//   0x2D62A0 ForwardField40To2D69C0
//   0x2D62C0 ReturnFalse2D62C0
//   0x2D62C8 ReturnFalse2D62C8
//   0x2D62D0 Forward2D62D0To2AA240
//   0x2D62F0 GetNearestModelExtent
//   0x2D63B0 FindNearestHit
//   0x2D6500 UpdateGroupBounds2D6500
//   0x2D6758 CreateGroup2D6758
//   0x2D68E8 ReleaseModelSet

// ===== 0x2CC3E8 FaceEdgeSeparation (was 002cc3e8_FaceEdgeSeparation.cpp) =====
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
namespace fn_002cc3e8 {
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
} // namespace fn_002cc3e8

// ===== 0x2CCD68 AddPlanePoint2CCD68 (was 002ccd68_AddPlanePoint2CCD68.cpp) =====
// 0x2CCD68 AddPlanePoint2CCD68 (count, points, p, normal; f12 the plane's d): adds p, moved onto the plane n.x = d, to a 16-byte point list
// unless it is too close (within the plane) to the last point (squared distance below the float at gp-0x7DC0: returns 0)
// or, with two or more points, to the first one (gp-0x7DBC: returns 1, the polygon closed). Else the point goes at the
// end, *count grows and it returns 0
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002ccd68 {
PS2X_DECOMP(0x2CCD68, AddPlanePoint2CCD68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t count = arg(ctx, 0), points = arg(ctx, 1), p = arg(ctx, 2), n = arg(ctx, 3);
    float *const f = ctx->f;
    const float d = f[12];
    const Frame frame(ctx, 0x10);
    const uint32_t gap = frame.at(0);
    // the offset from q to p within the plane, stored on the stack as the game does; its squared length
    auto inPlane = [&](uint32_t q) {
        const float x = sub_s(g.ldf(p + 0), g.ldf(q + 0)), y = sub_s(g.ldf(p + 4), g.ldf(q + 4)), z = sub_s(g.ldf(p + 8), g.ldf(q + 8));
        const float nx = g.ldf(n + 0), ny = g.ldf(n + 4), nz = g.ldf(n + 8);
        const float along = neg_s(add_s(add_s(mul_s(x, nx), mul_s(y, ny)), mul_s(z, nz)));
        const float px = add_s(x, mul_s(nx, along)), pz = add_s(z, mul_s(nz, along)), py = add_s(y, mul_s(ny, along));
        g.stf(gap + 0, px);
        g.stf(gap + 8, pz);
        g.stf(gap + 4, py);
        return add_s(add_s(mul_s(px, px), mul_s(py, py)), mul_s(pz, pz));
    };
    uint32_t c = g.ld32(count);
    if (c != 0)
    {
        f[0] = g.ldf(reg(ctx, 28) - 0x7DC0);
        if (lt_s(inPlane(points + (c << 4) - 0x10), f[0]))
        {
            ret(ctx, 0);
            return;
        }
        c = g.ld32(count);
        if (c >= 2)
        {
            f[0] = g.ldf(reg(ctx, 28) - 0x7DBC);
            if (lt_s(inPlane(points), f[0]))
            {
                ret(ctx, 1);
                return;
            }
        }
    }
    const float t = sub_s(d, add_s(add_s(mul_s(g.ldf(p + 0), g.ldf(n + 0)), mul_s(g.ldf(p + 4), g.ldf(n + 4))), mul_s(g.ldf(p + 8), g.ldf(n + 8))));
    const uint32_t at = points + (g.ld32(count) << 4);
    const uint32_t c2 = g.ld32(count);
    g.stf(at + 0, add_s(g.ldf(p + 0), mul_s(g.ldf(n + 0), t)));
    g.stf(at + 4, add_s(g.ldf(p + 4), mul_s(g.ldf(n + 4), t)));
    f[0] = mul_s(g.ldf(n + 8), t);
    g.stf(at + 8, add_s(g.ldf(p + 8), f[0]));
    g.st32(count, c2 + 1);
    ret(ctx, 0);
}
} // namespace fn_002ccd68

// ===== 0x2CCF40 ClipPolygonPair (was 002ccf40_ClipPolygonPair.cpp) =====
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
namespace fn_002ccf40 {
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
} // namespace fn_002ccf40

// ===== 0x2CE908 PairSeparation (was 002ce908_PairSeparation.cpp) =====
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
namespace fn_002ce908 {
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
} // namespace fn_002ce908

// ===== 0x2CEC78 HitTestAndReact2CE908 (was 002cec78_HitTestAndReact2CE908.cpp) =====
// 0x2CEC78 HitTestAndReact2CE908 (a0, obj, hit, f12): r = 0x2CE908(a0, obj, hit + 0x100, hit + 0x10C, t0 = hit + 0x110); when it hit and the
// distance hit->+0x110 is below f12, 0x2C68C8(obj, hit) and returns 1; else 0
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002cec78 {
PS2X_DECOMP(0x2CEC78, HitTestAndReact2CE908, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1), hit = arg(ctx, 2);
    const float limit = farg(ctx, 0);
    setReg(ctx, 8, hit + 0x110);
    jal(rdram, ctx, runtime, 0x2CE908u, {arg(ctx, 0), obj, hit + 0x100, hit + 0x10C});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[0] = g.ldf(hit + 0x110);
    if (!lt_s(ctx->f[0], limit))
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2C68C8u, {obj, hit});
    ret(ctx, 1);
}
} // namespace fn_002cec78

// ===== 0x2CECF8 MeshPairSupport (was 002cecf8_MeshPairSupport.cpp) =====
// 0x2CECF8 MeshPairSupport(out, dir, side, pair, offset): the support point of the pair's two meshes (pair +0 A,
// +4 B; geometry +8 with the mesh at +0x40, frame +0x10: rows +0 / +0x10 / +0x20, position +0x30) along dir.
// Returns out . dir in f0.
//   With side above 0, A's vertex furthest along dir and B's furthest along -dir; otherwise the other way round.
//   The direction is taken into each frame (row . dir; a missing frame leaves the stack words as they were), and
//   each vertex is found by climbing: from vertex 0 move to the neighbour (vertices +4, 0xC each; per-vertex edge
//   ranges +8, 16-bit [lo, hi); edge list +0x18, 16-bit; edges +0x14, 0xC each, the neighbour at +6) with the
//   largest dot product above the current one (the first of equals) until none is larger.
//   out +0xC..+0x14 = B's vertex in the world (x * row0 + y * row1 + z * row2 per column, plus the position), out
//   +0..+8 = A's minus B's (plus offset when there is one).
// Leaf; 0xE0-byte frame: -dir +0, the directions +0x10 / +0x20, A's world vertex +0x30, the turned ones +0x40 /
// +0x50, s7..s0 +0x60..+0xD0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002cecf8 {
PS2X_DECOMP(0x2CECF8, MeshPairSupport, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = reg(ctx, 4), dir = reg(ctx, 5), pair = reg(ctx, 7), offset = reg(ctx, 8);
    const int32_t side = static_cast<int32_t>(reg(ctx, 6));
    Frame f(ctx, 0xE0);
    const uint32_t sp = f.at(0);
    uint64_t saved[16]; // s0-s7
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    const int slotOf[8] = {0xD0, 0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint32_t a = g.ld32(pair), b = g.ld32(pair + 4u);
    const uint32_t frameB = g.ld32(b + 0x10u), frameA = g.ld32(a + 0x10u);
    const uint32_t meshA = g.ld32(g.ld32(a + 8u) + 0x40u), meshB = g.ld32(g.ld32(b + 8u) + 0x40u);
    const float dx = g.ldf(dir), dy = g.ldf(dir + 4u), dz = g.ldf(dir + 8u);
    g.stf(sp, neg_s(dx));
    g.stf(sp + 4u, neg_s(dy));
    g.stf(sp + 8u, neg_s(dz));
    const auto dot = [](float x0, float y0, float x1, float y1, float x2, float y2) {
        return add_s(add_s(mul_s(x0, y0), mul_s(x1, y1)), mul_s(x2, y2));
    };
    // into a frame: row k . v at to + k * 4
    const auto turn = [&](uint32_t frame, uint32_t to, float x, float y, float z) {
        for (uint32_t k = 0; k < 3; ++k)
        {
            const uint32_t row = frame + k * 0x10u;
            g.stf(to + k * 4u, dot(x, g.ldf(row), y, g.ldf(row + 4u), z, g.ldf(row + 8u)));
        }
    };
    const uint32_t dirOne = sp + 0x10u, dirTwo = sp + 0x20u;
    if (side > 0)
    {
        if (frameA != 0)
            turn(frameA, dirOne, dx, dy, dz);
        if (frameB != 0)
            turn(frameB, dirTwo, g.ldf(sp), g.ldf(sp + 4u), g.ldf(sp + 8u));
    }
    else
    {
        const float nx = g.ldf(sp), ny = g.ldf(sp + 4u), nz = g.ldf(sp + 8u);
        if (frameA != 0)
            turn(frameA, dirTwo, nx, ny, nz);
        if (frameB != 0)
            turn(frameB, dirOne, g.ldf(dir), g.ldf(dir + 4u), g.ldf(dir + 8u));
    }
    // the vertex of mesh furthest along the direction at d, climbing from vertex 0
    const auto climb = [&](uint32_t mesh, uint32_t d) {
        const float x = g.ldf(d), y = g.ldf(d + 4u), z = g.ldf(d + 8u);
        const uint32_t verts = g.ld32(mesh + 4u), ranges = g.ld32(mesh + 8u);
        const uint32_t list = g.ld32(mesh + 0x18u), edges = g.ld32(mesh + 0x14u);
        const auto along = [&](uint32_t v) {
            const uint32_t p = verts + v * 0xCu;
            return dot(x, g.ldf(p), y, g.ldf(p + 4u), z, g.ldf(p + 8u));
        };
        uint32_t v = 0;
        for (;;)
        {
            float best = along(v);
            uint32_t next = v;
            const uint32_t lo = g.ld16(ranges + v * 2u), hi = g.ld16(ranges + v * 2u + 2u);
            for (uint32_t j = lo; j < hi; ++j)
            {
                const uint32_t n = g.ld16(edges + g.ld16(list + j * 2u) * 0xCu + 6u);
                const float d2 = along(n);
                if (lt_s(best, d2))
                {
                    best = d2;
                    next = n;
                }
            }
            if (next == v)
                return v;
            v = next;
        }
    };
    const uint32_t va = climb(meshA, side > 0 ? dirOne : dirTwo);
    const uint32_t vb = climb(meshB, side > 0 ? dirTwo : dirOne);
    // a vertex into the world: per column k, x * row0[k] + y * row1[k] + z * row2[k]
    const auto world = [&](uint32_t frame, uint32_t p, uint32_t k) {
        return dot(g.ldf(p), g.ldf(frame + k * 4u), g.ldf(p + 4u), g.ldf(frame + 0x10u + k * 4u), g.ldf(p + 8u),
                   g.ldf(frame + 0x20u + k * 4u));
    };
    const uint32_t pa = g.ld32(meshA + 4u) + va * 0xCu;
    float wa[3];
    for (uint32_t k = 0; k < 3; ++k)
    {
        wa[k] = world(frameA, pa, k);
        g.stf(sp + 0x40u + k * 4u, wa[k]);
    }
    for (uint32_t k = 0; k < 3; ++k)
    {
        wa[k] = add_s(wa[k], g.ldf(frameA + 0x30u + k * 4u));
        g.stf(sp + 0x30u + k * 4u, wa[k]);
    }
    const uint32_t pb = g.ld32(meshB + 4u) + vb * 0xCu;
    float wb[3];
    for (uint32_t k = 0; k < 3; ++k)
    {
        wb[k] = world(frameB, pb, k);
        g.stf(sp + 0x50u + k * 4u, wb[k]);
    }
    for (uint32_t k = 0; k < 3; ++k)
    {
        wb[k] = add_s(wb[k], g.ldf(frameB + 0x30u + k * 4u));
        g.stf(out + 0xCu + k * 4u, wb[k]);
    }
    float diff[3];
    for (uint32_t k = 0; k < 3; ++k)
    {
        diff[k] = sub_s(wa[k], wb[k]);
        g.stf(out + k * 4u, diff[k]);
    }
    if (offset != 0)
        for (uint32_t k = 0; k < 3; ++k)
            g.stf(out + k * 4u, add_s(diff[k], g.ldf(offset + k * 4u)));
    ctx->f[0] = dot(g.ldf(out), g.ldf(dir), g.ldf(out + 4u), g.ldf(dir + 4u), g.ldf(out + 8u), g.ldf(dir + 8u));
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    retVoid(ctx);
}
} // namespace fn_002cecf8

// ===== 0x2CFDA0 PairSupportPoint (was 002cfda0_PairSupportPoint.cpp) =====
// 0x2CFDA0 PairSupportPoint (out, dir, flip, pair, t0 = offset or 0): the support point of the difference of the two shapes of `pair` along
// dir (the support mapping used by a GJK-style distance test). pair +0 / +4 are the shapes; each shape's +8 is its
// geometry (+0x5C points at its u16 type) and +0x10 its transform. When both are type 7 it hands over to 0x2CECF8.
// Otherwise it asks 0x2A9890 for shape 0's furthest point along dir and shape 1's along -dir (the other way round when
// flip > 0), stores shape 1's point at out +0xC and the difference at out +0 (plus the offset when there is one),
// and returns out . dir in f0
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002cfda0 {
PS2X_DECOMP(0x2CFDA0, PairSupportPoint, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = arg(ctx, 0), dir = arg(ctx, 1), pair = arg(ctx, 3), offset = arg(ctx, 4);
    const int32_t flip = static_cast<int32_t>(arg(ctx, 2));
    float *const f = ctx->f;
    const Frame frame(ctx, 0x70);
    auto type = [&](uint32_t shape) { return g.ld16(g.ld32(g.ld32(shape + 8) + 0x5C)); };
    if (type(g.ld32(pair)) == 7 && type(g.ld32(pair + 4)) == 7)
    {
        jal(rdram, ctx, runtime, 0x2CECF8u, {out, dir}); // a2, a3 and t0 go on as they came in
        retVoid(ctx);
        return;
    }
    const uint32_t back = frame.at(0), first = frame.at(0x10); // -dir, shape 0's point
    f[0] = g.ldf(dir + 0);
    f[1] = g.ldf(dir + 4);
    f[2] = g.ldf(dir + 8);
    f[0] = neg_s(f[0]);
    f[1] = neg_s(f[1]);
    f[2] = neg_s(f[2]);
    g.stf(back + 0, f[0]);
    g.stf(back + 4, f[1]);
    g.stf(back + 8, f[2]);
    // PS2RECOMP-QUIRK: blez tests only the low 32 bits of the incoming a2 in PS2Recomp (all 64 on the PS2)
    const uint32_t dir0 = flip > 0 ? dir : back, dir1 = flip > 0 ? back : dir;
    uint32_t shape = g.ld32(pair);
    jal(rdram, ctx, runtime, 0x2A9890u, {g.ld32(shape + 8), g.ld32(shape + 0x10), dir0, first});
    shape = g.ld32(pair + 4);
    jal(rdram, ctx, runtime, 0x2A9890u, {g.ld32(shape + 8), g.ld32(shape + 0x10), dir1, out + 0xC});
    f[2] = g.ldf(first + 0);
    f[0] = g.ldf(out + 0xC);
    f[3] = g.ldf(first + 4);
    f[4] = sub_s(f[2], f[0]);
    f[1] = g.ldf(out + 0x10);
    f[2] = g.ldf(first + 8);
    f[0] = g.ldf(out + 0x14);
    f[3] = sub_s(f[3], f[1]);
    g.stf(out + 0, f[4]);
    f[2] = sub_s(f[2], f[0]);
    g.stf(out + 4, f[3]);
    g.stf(out + 8, f[2]);
    if (offset != 0)
    {
        f[0] = g.ldf(offset + 0);
        f[0] = add_s(f[4], f[0]);
        g.stf(out + 0, f[0]);
        f[1] = g.ldf(offset + 4);
        f[1] = add_s(f[3], f[1]);
        g.stf(out + 4, f[1]);
        f[0] = g.ldf(offset + 8);
        f[0] = add_s(f[2], f[0]);
        g.stf(out + 8, f[0]);
    }
    f[0] = g.ldf(dir + 0);
    f[2] = g.ldf(out + 0);
    f[3] = g.ldf(out + 4);
    f[4] = g.ldf(dir + 4);
    f[2] = mul_s(f[2], f[0]);
    f[0] = g.ldf(out + 8);
    f[3] = mul_s(f[3], f[4]);
    f[1] = g.ldf(dir + 8);
    f[0] = mul_s(f[0], f[1]);
    f[2] = add_s(f[2], f[3]);
    f[0] = add_s(f[2], f[0]);
    retVoid(ctx);
}
} // namespace fn_002cfda0

// ===== 0x2CFF40 GjkDistance (was 002cff40_GjkDistance.cpp) =====
// 0x2CFF40 GjkDistance(shapes, extra, simplex, pointOut, planeOut, distOut; f12 limit, f13 scale): the GJK-style
// search for the separation of two shapes, with the simplex handled by the VU0 helpers 0x2D4F08 / 0x2D4EE8 (VU0
// vi1 / vi2 cleared first). Constants at gp-0x7DA4.. : tolerance = f13 * gp-0x7DA4, distance bound = tolerance *
// gp-0x7DA0 + 1 + limit; the search direction starts as (0.5, gp-0x7D9C, gp-0x7D98). simplex +0x18 = 0.
// Each round: d = 0x2CFDA0(simplex, dir, -1, shapes, extra) (the new support point lands in the simplex).
//   d above the limit: separated: *pointOut = dir, dir = the closest point 0x2D4F08 gives, *planeOut =
//     dir . pointOut + d * 0.5, *distOut = d; returns 2.
//   The best d so far times gp-0x7D94 above the bound, or (with bound and d above 0 and a repeat seen already, or
//     40 rounds gone) as converged: the same with 1.
//   Otherwise (after 4 rounds) a support point within gp-0x7D90 (sum of |differences|) of one of the last two counts
//   as a repeat (six of them: 0, as do 51 rounds); the point goes into the history slot (round & 1), 0x2D4EE8(out,
//   the simplex's first two points) gives the new direction (simplex +0x18 = 15 when it returns non-0) and the
//   bound becomes its length (0x2B4830(dir, dir)); the search goes on while +0x18 < 15 and the tolerance is below
//   the bound, else *distOut = -1 and 1.
// f0 is left as the game leaves it (0 or the last repeat distance on the 0 returns).
// 0x1E0-byte frame: history +0 / +0xC, dir +0x20, closest +0x30 / +0x70 (with work +0x60 / +0xA0), the helper's
// out +0xB0 and inputs +0xC0 / +0xD0, shapes +0xF0, ra +0x100, fp +0x110, s7..s0 +0x120..+0x190, f20..f26
// +0x1A0..+0x1D0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002cff40 {
PS2X_DECOMP(0x2CFF40, GjkDistance, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t extra64 = reg64(ctx, 5);
    const uint32_t simplex = reg(ctx, 6), pointOut = reg(ctx, 7), planeOut = reg(ctx, 8), distOut = reg(ctx, 9);
    const float limit = ctx->f[12];
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x1E0);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[8] = {0x190, 0x180, 0x170, 0x160, 0x150, 0x140, 0x130, 0x120}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x110u, saved[16]);
    g.st64(sp + 0x118u, saved[17]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x100u, ra);
    float fs[7]; // f20..f26
    for (int i = 0; i < 7; ++i)
    {
        fs[i] = ctx->f[20 + i];
        g.stf(sp + 0x1A0u + i * 8u, fs[i]);
    }
    float f0 = 0.0f;
    const auto finish = [&](uint32_t result) {
        ctx->f[0] = f0;
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        for (int i = 0; i < 7; ++i)
            ctx->f[20 + i] = g.ldf(sp + 0x1A0u + i * 8u);
        setReg(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return ctx->f[0]; };
    const uint32_t dir = sp + 0x20u;
    const float tolerance = mul_s(ctx->f[13], g.ldf(gp - 0x7DA4u));
    float bound = add_s(add_s(mul_s(tolerance, g.ldf(gp - 0x7DA0u)), 1.0f), limit);
    g.st32(sp + 0xF0u, reg(ctx, 4));
    g.stf(dir + 4u, g.ldf(gp - 0x7D9Cu));
    g.stf(dir + 8u, g.ldf(gp - 0x7D98u));
    g.st32(simplex + 0x18u, 0);
    g.stf(dir, 0.5f);
    ctx->vi[2] = 0;
    ctx->vi[1] = 0;
    const auto giveUp = [&]() {
        f0 = -1.0f;
        g.stf(distOut, f0);
        finish(1);
    };
    if (!lt_s(tolerance, bound))
        return giveUp();
    const float growth = g.ldf(gp - 0x7D94u);
    // *pointOut = dir, dir = the closest point from 0x2D4F08(work, closest), the plane value and distance
    const auto report = [&](uint32_t work, uint32_t closest, float d, bool viaT) {
        if (viaT) // (copied through t0 / t1)
        {
            setReg64(ctx, 8, g.ld64(dir));
            setReg(ctx, 9, g.ld32(dir + 8u));
        }
        const uint32_t x = g.ld32(dir), y = g.ld32(dir + 4u), z = g.ld32(dir + 8u);
        g.st32(pointOut, x);
        g.st32(pointOut + 4u, y);
        g.st32(pointOut + 8u, z);
        setReg(ctx, 4, work);
        setReg(ctx, 5, closest);
        fn(0x2D4F08u);
        const float half = mul_s(d, 0.5f);
        const float nx = g.ldf(closest), ny = g.ldf(closest + 4u), nz = g.ldf(closest + 8u);
        const float px = g.ldf(pointOut), py = g.ldf(pointOut + 4u), pz = g.ldf(pointOut + 8u);
        g.stf(dir, nx);
        g.stf(dir + 4u, ny);
        g.stf(dir + 8u, nz);
        f0 = add_s(add_s(add_s(mul_s(nx, px), mul_s(ny, py)), mul_s(nz, pz)), half);
        g.stf(planeOut, f0);
        g.stf(distOut, d);
    };
    float best = 0.0f;
    uint32_t round = 1, repeats = 0;
    for (;;)
    {
        setReg(ctx, 7, g.ld32(sp + 0xF0u));
        setReg(ctx, 4, simplex);
        setReg(ctx, 5, dir);
        setReg(ctx, 6, 0xFFFFFFFFu);
        setReg64(ctx, 8, extra64);
        const float d = fn(0x2CFDA0u);
        if (lt_s(limit, d))
        {
            report(sp + 0x60u, sp + 0x30u, d, false);
            return finish(2);
        }
        if (lt_s(best, d))
            best = d;
        bool converged = lt_s(bound, mul_s(best, growth));
        if (!converged)
        {
            f0 = 0.0f;
            if (lt_s(0.0f, bound) && lt_s(0.0f, d))
            {
                if (repeats != 0)
                    converged = true;
                else
                {
                    converged = !(static_cast<int32_t>(round) < 0x29);
                    ++round;
                }
            }
            else
                ++round;
        }
        if (converged)
        {
            report(sp + 0xA0u, sp + 0x70u, d, true);
            return finish(1);
        }
        if (!(static_cast<int32_t>(round) < 0x33))
            return finish(0);
        bool repeat = false;
        if (!(static_cast<int32_t>(round) < 4))
        {
            const float eps = g.ldf(gp - 0x7D90u);
            const float x = g.ldf(simplex), y = g.ldf(simplex + 4u), z = g.ldf(simplex + 8u);
            const auto apart = [&](uint32_t h) {
                return add_s(add_s(abs_s(sub_s(x, g.ldf(h))), abs_s(sub_s(y, g.ldf(h + 4u)))),
                             abs_s(sub_s(z, g.ldf(h + 8u))));
            };
            f0 = apart(sp);
            repeat = lt_s(f0, eps);
            if (!repeat)
            {
                f0 = apart(sp + 0xCu);
                repeat = lt_s(f0, eps);
            }
        }
        if (repeat && !(static_cast<int32_t>(++repeats) < 6))
            return finish(0);
        // the point into the history slot, then the new direction
        const uint32_t slot = sp + (round & 1u) * 12u;
        float s[6];
        for (uint32_t k = 0; k < 6; ++k)
            s[k] = g.ldf(simplex + k * 4u);
        setReg64(ctx, 7, g.ld64(simplex));
        setReg(ctx, 8, g.ld32(simplex + 8u));
        g.st32(slot, g.ld32(simplex));
        g.st32(slot + 4u, g.ld32(simplex + 4u));
        g.st32(slot + 8u, reg(ctx, 8));
        for (uint32_t k = 0; k < 3; ++k)
        {
            g.stf(sp + 0xC0u + k * 4u, s[k]);
            g.stf(sp + 0xD0u + k * 4u, s[3 + k]);
        }
        setReg(ctx, 4, sp + 0xB0u);
        setReg(ctx, 5, sp + 0xC0u);
        setReg(ctx, 6, sp + 0xD0u);
        call(rdram, ctx, runtime, 0x2D4EE8u);
        if (reg(ctx, 2) != 0)
            g.st32(simplex + 0x18u, 0xF);
        setReg(ctx, 6, 0xF);
        const float bx = g.ldf(sp + 0xB0u), by = g.ldf(sp + 0xB4u), bz = g.ldf(sp + 0xB8u);
        g.stf(dir, bx);
        g.stf(dir + 4u, by);
        g.stf(dir + 8u, bz);
        setReg(ctx, 4, dir);
        setReg(ctx, 5, dir);
        bound = fn(0x2B4830u);
        if (!(static_cast<int32_t>(g.ld32(simplex + 0x18u)) < 0xF) || !lt_s(tolerance, bound))
            return giveUp();
    }
}
} // namespace fn_002cff40

// ===== 0x2D0320 FindSeparatingAxis (was 002d0320_FindSeparatingAxis.cpp) =====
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
namespace fn_002d0320 {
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
} // namespace fn_002d0320

// ===== 0x2D0D30 FindPairContact (was 002d0d30_FindPairContact.cpp) =====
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
namespace fn_002d0d30 {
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
} // namespace fn_002d0d30

// ===== 0x2D1230 HitTestAndReact2D0D30 (was 002d1230_HitTestAndReact2D0D30.cpp) =====
// 0x2D1230 HitTestAndReact2D0D30 (a0, obj, hit, f12): r = 0x2D0D30(a0, obj, hit + 0x100, hit + 0x10C, t0 = hit + 0x110); when it hit and the
// distance hit->+0x110 is below f12, 0x2C68C8(obj, hit) and returns 1; else 0
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002d1230 {
PS2X_DECOMP(0x2D1230, HitTestAndReact2D0D30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1), hit = arg(ctx, 2);
    const float limit = farg(ctx, 0);
    setReg(ctx, 8, hit + 0x110);
    jal(rdram, ctx, runtime, 0x2D0D30u, {arg(ctx, 0), obj, hit + 0x100, hit + 0x10C});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[0] = g.ldf(hit + 0x110);
    if (!lt_s(ctx->f[0], limit))
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2C68C8u, {obj, hit});
    ret(ctx, 1);
}
} // namespace fn_002d1230

// ===== 0x2D12B0 QueryAtomsInBox (was 002d12b0_QueryAtomsInBox.cpp) =====
// 0x2D12B0 QueryAtomsInBox(world, box, results): collects the atoms of a collision world that touch a box (two
// quadwords, min / max). world +0xC is the atom array (0x60 bytes each), +0x10 the atom count, +0x28 a bit set
// (one bit per atom, cleared first) so each atom is tested once; +0x30 a list of atoms kept outside the grid (u16
// count +0x36, pointer array +0x38); +0x0 / +4 / +8 the grid cell scales, +0x14 / +0x18 the bucket entry arrays
// and counts of a hashed grid (mask +0x1C, used when +0x2C is set; +0x50 what 0x2B41D8 needs for the box's cells).
// A grid cell entry is {s16 x, y, z, u16 count +6, atom pointers +8}, 0xC bytes, and its bucket is the
// Jenkins mix of (x, y, z) masked. An atom is tested by its box: when 0x683034 holds 0x3372F0 and the atom's
// shape (+0x5C -> u16) is 1..5, 0x2D4AF0 gives the box and the VU0 microprogram 0xDF0 the overlap; otherwise
// 0x2A9CC0 and 0x2B4250. A touching atom is appended to results (+0 records of 0x14 bytes, +4 count, +8
// capacity) as {+8 atom, +0xC its index, +0x10 atom}. Returns the number of records added.
// 0x160-byte frame: the cell bounds +0..+0x18, 0x2B41D8's output +0x20, the atom boxes +0x40 / +0x60, box +0x80,
// the first count +0x84, z >> 13 +0x88, the bit set +0x8C, the next x / y / z +0x90 / +0x94 / +0x98, t1 +0xA0,
// ra +0xB0, fp / s7..s0 +0xC0..+0x140, f20 +0x150.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see upper_fpu.h and RECOMP_QUIRKS.md).
// \nPS2RECOMP-QUIRK: the vcallms runs the VU0 microprogram through the runtime (executeVU0Microprogram), as
// PS2Recomp's code does; on the PS2 the VU0 runs it in parallel with the EE (see RECOMP_QUIRKS.md).
#include "upper_fpu.h"
#include "mpeg_mmi.h"
namespace fn_002d12b0 {
PS2X_DECOMP(0x2D12B0, QueryAtomsInBox, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t world = arg(ctx, 0), box = arg(ctx, 1), results = arg(ctx, 2);
    Frame f(ctx, 0x160);
    const uint32_t sp = f.at(0);
    const int savedRegs[9] = {16, 17, 18, 19, 20, 21, 22, 23, 30};
    const uint32_t savedAt[9] = {0x140u, 0x130u, 0x120u, 0x110u, 0x100u, 0xF0u, 0xE0u, 0xD0u, 0xC0u};
    for (int i = 0; i < 9; ++i)
    {
        mpeg_mmi::Quad q;
        std::memcpy(q.b, &ctx->r[savedRegs[i]], 16);
        mpeg_mmi::sq(g, sp + savedAt[i], q);
    }
    g.st64(sp + 0xB0u, reg64(ctx, 31));
    g.stf(sp + 0x150u, ctx->f[20]);
    setReg64(ctx, 23, reg64(ctx, 4));
    setReg64(ctx, 30, reg64(ctx, 6));
    g.st32(sp + 0x80u, box);

    // Clear the bit set.
    const uint32_t words = (g.ld32(world + 0x10u) + 0x1Fu) >> 5;
    g.st32(sp + 0x84u, words);
    g.st32(sp + 0x84u, words - 1u);
    if (words != 0)
    {
        const uint32_t bits = g.ld32(world + 0x28u);
        for (uint32_t i = words; i-- != 0;)
            g.st32(bits + i * 4u, 0);
    }
    g.st32(sp + 0x84u, g.ld32(results + 4u));

    const auto atomIndex = [&](uint32_t atom) {
        return static_cast<uint32_t>(static_cast<int32_t>((atom - g.ld32(world + 0xCu)) * 0xAAAAAAABu) >> 5);
    };
    // Tests one atom against the box (its own box goes to frame + boxAt); appends it when it touches.
    const auto testAtom = [&](uint32_t slot, uint32_t index, uint32_t boxAt, bool keepT1) {
        uint32_t touches;
        const uint32_t atom = g.ld32(slot);
        if (g.ld32(0x683034u) == 0x3372F0u && g.ld16(g.ld32(atom + 0x5Cu)) - 1u < 5u)
        {
            setReg(ctx, 4, atom);
            setReg(ctx, 5, 0);
            setReg(ctx, 6, 0);
            setReg(ctx, 7, sp + boxAt);
            mpeg_mmi::Quad t1;
            if (keepT1)
            {
                std::memcpy(t1.b, &ctx->r[9], 16);
                mpeg_mmi::sq(g, sp + 0xA0u, t1);
            }
            call(rdram, ctx, runtime, 0x2D4AF0u);
            const uint32_t mine = sp + boxAt, other = g.ld32(sp + 0x80u);
            setReg(ctx, 4, mine);
            setReg(ctx, 3, other);
            const auto quad = [&](uint32_t a) {
                const mpeg_mmi::Quad q = mpeg_mmi::lq(g, a);
                __m128 v;
                std::memcpy(&v, q.b, 16);
                return v;
            };
            ctx->vu0_vf[2] = quad(mine);
            ctx->vu0_vf[1] = quad(mine + 0x10u);
            ctx->vu0_vf[4] = quad(other);
            ctx->vu0_vf[3] = quad(other + 0x10u);
            setReg(ctx, 8, std::bit_cast<uint32_t>(ctx->f[20]));
            ctx->vu0_vf[5] = _mm_castsi128_ps(ctx->r[8]);
            ctx->vu0_tpc = 0xDF0;
            runtime->executeVU0Microprogram(rdram, ctx, 0xDF0);
            touches = ctx->vi[1];
            setReg(ctx, 2, touches);
            if (keepT1)
            {
                t1 = mpeg_mmi::lq(g, sp + 0xA0u);
                std::memcpy(&ctx->r[9], t1.b, 16);
            }
        }
        else
        {
            setReg(ctx, 4, g.ld32(slot));
            setReg(ctx, 5, 0);
            setReg(ctx, 6, 0);
            setReg(ctx, 7, sp + boxAt);
            mpeg_mmi::Quad t1;
            if (keepT1)
            {
                std::memcpy(t1.b, &ctx->r[9], 16);
                mpeg_mmi::sq(g, sp + 0xA0u, t1);
            }
            call(rdram, ctx, runtime, 0x2A9CC0u);
            setReg(ctx, 5, g.ld32(sp + 0x80u));
            setReg(ctx, 4, sp + boxAt);
            call(rdram, ctx, runtime, 0x2B4250u);
            touches = reg(ctx, 2);
            if (keepT1)
            {
                t1 = mpeg_mmi::lq(g, sp + 0xA0u);
                std::memcpy(&ctx->r[9], t1.b, 16);
            }
        }
        if (touches == 0)
            return;
        const uint32_t count = g.ld32(results + 4u);
        if (count < g.ld32(results + 8u))
        {
            g.st32(results + 4u, count + 1u);
            const uint32_t rec = g.ld32(results) + count * 0x14u;
            g.st32(rec + 8u, g.ld32(slot));
            g.st32(rec + 0xCu, index);
            g.st32(rec + 0x10u, g.ld32(slot));
        }
    };
    // Tests the atoms of a list (u16 count +6, pointers +8) not yet seen.
    const auto testList = [&](uint32_t list, uint32_t boxAt, bool fromGrid) {
        if (g.ld16(list + 6u) == 0)
            return;
        ctx->f[20] = 0.0f;
        uint32_t slot = g.ld32(list + 8u);
        const uint32_t bitsBase = g.ld32(world + 0x28u);
        if (fromGrid)
            setReg(ctx, 9, 1);
        for (uint32_t i = 0; i < g.ld16(list + 6u); ++i, slot += 4u)
        {
            const uint32_t index = atomIndex(g.ld32(slot));
            setReg(ctx, 17, index);
            const uint32_t word = (fromGrid ? g.ld32(sp + 0x8Cu) : bitsBase) + (index >> 5) * 4u;
            const uint32_t bit = 1u << (index & 0x1Fu);
            const uint32_t seen = g.ld32(word);
            if ((seen & bit) != 0)
                continue;
            g.st32(word, seen | bit);
            testAtom(slot, index, boxAt, fromGrid);
        }
    };

    testList(world + 0x30u, 0x40u, false);

    if (g.ld32(world + 0x2Cu) != 0)
    {
        // The box's grid cells, from 0x2B41D8 (max x / y / z at +0x20, min at +0x30), scaled.
        setReg(ctx, 4, sp + 0x20u);
        setReg(ctx, 5, g.ld32(sp + 0x80u));
        setReg(ctx, 6, world + 0x50u);
        call(rdram, ctx, runtime, 0x2B41D8u);
        const float sx = g.ldf(world), sy = g.ldf(world + 4u), sz = g.ldf(world + 8u);
        g.st32(sp + 0x14u, static_cast<uint32_t>(cvtws(mul_s(g.ldf(sp + 0x34u), sy))));
        const int32_t yTo = cvtws(mul_s(g.ldf(sp + 0x24u), sy));
        g.st32(sp + 0x0u, static_cast<uint32_t>(cvtws(mul_s(g.ldf(sp + 0x20u), sx))));
        g.st32(sp + 0x8u, static_cast<uint32_t>(cvtws(mul_s(g.ldf(sp + 0x28u), sz))));
        g.st32(sp + 0x4u, static_cast<uint32_t>(yTo));
        g.st32(sp + 0x10u, static_cast<uint32_t>(cvtws(mul_s(g.ldf(sp + 0x30u), sx))));
        ctx->f[0] = mul_s(g.ldf(sp + 0x38u), sz);
        g.st32(sp + 0x18u, static_cast<uint32_t>(cvtws(ctx->f[0])));
        const auto sint = [&](uint32_t o) { return static_cast<int32_t>(g.ld32(sp + o)); };
        int32_t y = sint(0x14u);
        if (!(sint(0x4u) < y))
        {
            do
            {
                g.st32(sp + 0x94u, static_cast<uint32_t>(y + 1));
                int32_t z = sint(0x18u);
                if (!(sint(0x8u) < z))
                {
                    do
                    {
                        int32_t x = sint(0x10u);
                        g.st32(sp + 0x98u, static_cast<uint32_t>(z + 1));
                        if (!(sint(0x0u) < x))
                        {
                            g.st32(sp + 0x88u, static_cast<uint32_t>(z >> 13));
                            do
                            {
                                // Jenkins mix of (x, y, z); the cell's bucket is c & mask.
                                int32_t a = static_cast<int32_t>((static_cast<uint32_t>(x) - y - z) ^ g.ld32(sp + 0x88u));
                                const uint32_t mask = g.ld32(world + 0x1Cu);
                                int32_t b = static_cast<int32_t>((static_cast<uint32_t>(y) - z - a) ^ (static_cast<uint32_t>(a) << 8));
                                int32_t c = static_cast<int32_t>((static_cast<uint32_t>(z) - a - b) ^ static_cast<uint32_t>(b >> 13));
                                a = static_cast<int32_t>((static_cast<uint32_t>(a) - b - c) ^ static_cast<uint32_t>(c >> 12));
                                b = static_cast<int32_t>((static_cast<uint32_t>(b) - c - a) ^ (static_cast<uint32_t>(a) << 16));
                                c = static_cast<int32_t>((static_cast<uint32_t>(c) - a - b) ^ static_cast<uint32_t>(b >> 5));
                                a = static_cast<int32_t>((static_cast<uint32_t>(a) - b - c) ^ static_cast<uint32_t>(c >> 3));
                                b = static_cast<int32_t>((static_cast<uint32_t>(b) - c - a) ^ (static_cast<uint32_t>(a) << 10));
                                c = static_cast<int32_t>((static_cast<uint32_t>(c) - a - b) ^ static_cast<uint32_t>(b >> 15));
                                const uint32_t bucket = static_cast<uint32_t>(c) & mask;
                                g.st32(sp + 0x90u, static_cast<uint32_t>(x + 1));
                                uint32_t left = g.ld32(g.ld32(world + 0x18u) + bucket * 4u);
                                uint32_t entry = g.ld32(g.ld32(world + 0x14u) + bucket * 4u);
                                uint32_t cell = 0;
                                for (; left != 0; --left, entry += 0xCu)
                                {
                                    if (static_cast<int32_t>(static_cast<int16_t>(g.ld16(entry))) == x &&
                                        static_cast<int32_t>(static_cast<int16_t>(g.ld16(entry + 2u))) == y &&
                                        static_cast<int32_t>(static_cast<int16_t>(g.ld16(entry + 4u))) == z)
                                    {
                                        cell = entry;
                                        break;
                                    }
                                }
                                setReg(ctx, 19, cell);
                                if (cell != 0)
                                {
                                    g.st32(sp + 0x8Cu, g.ld32(world + 0x28u));
                                    setReg(ctx, 8, static_cast<uint32_t>(x));
                                    testList(cell, 0x60u, true);
                                }
                                x = sint(0x90u);
                            } while (!(sint(0x0u) < x));
                        }
                        z = sint(0x98u);
                    } while (!(sint(0x8u) < z));
                }
                y = sint(0x94u);
            } while (!(sint(0x4u) < y));
        }
    }
    setReg(ctx, 2, g.ld32(results + 4u) - g.ld32(sp + 0x84u));
    for (int i = 0; i < 9; ++i)
    {
        const mpeg_mmi::Quad q = mpeg_mmi::lq(g, sp + savedAt[i]);
        std::memcpy(&ctx->r[savedRegs[i]], q.b, 16);
    }
    setReg64(ctx, 31, g.ld64(sp + 0xB0u));
    ctx->f[20] = g.ldf(sp + 0x150u);
    retVoid(ctx); // v0 set above
}
} // namespace fn_002d12b0

// ===== 0x2D1870 PackCollisionMesh (was 002d1870_PackCollisionMesh.cpp) =====
// 0x2D1870 PackCollisionMesh(object, out): packs the object's collision mesh (object +0x40) into one block of words
// from the game's alloc hook (*(0x730FC8 +0x108)(4 * (2 * (verts + 1) + 5 * edges + 0x26 + planes), 0x30900),
// verts = mesh +0x1C, edges +0x78, planes +0x7C; *out = the block):
//   0x26 header words: 0x10000001, mesh +0x10, whether object +0x44 is 0x2D26B0, mesh +0..+8, +0x1C, +0x2C, the
//   halfwords +0x30 / +0x32 / +0x34 (signed) and +0x36, then mesh +0x3C..+0x48, +0x50..+0x58, +0x60..+0x68,
//   +0x70..+0x84, +0x88..+0x90, +0x94..+0x9C and +0xA0..+0xAC;
//   verts + 1 words copied from mesh +0x18; as many word offsets from mesh +0x14 turned into indexes
//   ((p - mesh +0x20) / 12); per edge (12 bytes from mesh +0x20) its three signed halfwords, the fourth and
//   (word +8 - mesh +0x24) / 4; per plane (words from mesh +0x24) (p - mesh +0xC) / 48.
// The divisions are the game's multiply-by-inverse (0xAAAAAAAB) and arithmetic shifts. Returns the word count.
// (The copy loops are unrolled by four in the game; a count with the top bit set would run on, as in the game.)
// 0x50-byte frame: ra +0, s3 +0x10, s2 +0x20, s1 +0x30, s0 +0x40.
#include "ps2x_decomp.h"
namespace fn_002d1870 {
PS2X_DECOMP(0x2D1870, PackCollisionMesh, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = reg(ctx, 4), out = reg(ctx, 5);
    Frame f(ctx, 0x50);
    const uint32_t sp = f.at(0);
    uint64_t saved[8]; // s0-s3
    std::memcpy(saved, &ctx->r[16], 8 * sizeof(uint64_t));
    const int slotOf[4] = {0x40, 0x30, 0x20, 0x10}; // s0..s3
    for (int i = 0; i < 4; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    const uint32_t mesh = g.ld32(object + 0x40u);
    const uint32_t edges = g.ld32(mesh + 0x78u), planes = g.ld32(mesh + 0x7Cu);
    const uint32_t verts = g.ld32(mesh + 0x1Cu) + 1u;
    setReg(ctx, 5, 0x30900u);
    setReg(ctx, 6, edges);
    setReg(ctx, 7, planes);
    setReg(ctx, 4, ((verts * 2u + (edges * 5u + 0x26u)) + planes) << 2);
    call(rdram, ctx, runtime, g.ld32(0x730FC8u + 0x108u));
    const uint32_t block = reg(ctx, 2);
    // the header
    g.st32(block, 0x10000001u);
    g.st32(block + 4u, g.ld32(mesh + 0x10u));
    g.st32(block + 8u, g.ld32(object + 0x44u) == 0x2D26B0u ? 1u : 0u);
    const auto copy = [&](uint32_t to, uint32_t from, uint32_t words) {
        for (uint32_t w = 0; w < words; ++w)
            g.st32(block + to + w * 4u, g.ld32(mesh + from + w * 4u));
    };
    copy(0xC, 0x0, 3);
    g.st32(block + 0x18u, g.ld32(mesh + 0x1Cu));
    g.st32(block + 0x1Cu, g.ld32(mesh + 0x2Cu));
    g.st32(block + 0x20u, static_cast<uint32_t>(static_cast<int16_t>(g.ld16(mesh + 0x30u))));
    g.st32(block + 0x24u, static_cast<uint32_t>(static_cast<int16_t>(g.ld16(mesh + 0x32u))));
    const uint32_t h36 = g.ld16(mesh + 0x36u);
    g.st32(block + 0x2Cu, h36);
    g.st32(block + 0x28u, static_cast<uint32_t>(static_cast<int16_t>(g.ld16(mesh + 0x34u))));
    copy(0x30, 0x3C, 4);
    copy(0x40, 0x50, 3);
    copy(0x4C, 0x60, 3);
    copy(0x58, 0x70, 6);
    copy(0x70, 0x88, 3);
    copy(0x7C, 0x94, 3);
    copy(0x88, 0xA0, 4);
    uint32_t at = 0x26; // words written
    const auto put = [&](uint32_t v) { g.st32(block + at * 4u, v); ++at; };
    // count words through the game's unrolled loop (exactly count for a count below 0x80000000)
    const auto unrolled = [&](uint32_t count, const auto &body) {
        uint32_t k = 0;
        if (static_cast<int32_t>(count) <= 0)
            body(k++);
        else
            for (uint32_t r = count & 3u; r != 0; --r)
                body(k++);
        if (static_cast<int32_t>(count) > 0 && (count & 3u) == 0)
            for (int q = 0; q < 4; ++q)
                body(k++);
        while (k < count)
            for (int q = 0; q < 4; ++q)
                body(k++);
    };
    if (verts != 0)
    {
        const uint32_t from = g.ld32(mesh + 0x18u);
        unrolled(verts, [&](uint32_t k) { put(g.ld32(from + k * 4u)); });
        const uint32_t offsets = g.ld32(mesh + 0x14u), base = g.ld32(mesh + 0x20u);
        unrolled(verts, [&](uint32_t k) {
            put(static_cast<uint32_t>(static_cast<int32_t>((g.ld32(offsets + k * 4u) - base) * 0xAAAAAAABu) >> 2));
        });
    }
    if (g.ld32(mesh + 0x78u) != 0)
    {
        const uint32_t base = g.ld32(mesh + 0x24u);
        uint32_t edge = g.ld32(mesh + 0x20u);
        for (uint32_t k = 0; k == 0 || k < g.ld32(mesh + 0x78u); ++k, edge += 12u)
        {
            put(static_cast<uint32_t>(static_cast<int16_t>(g.ld16(edge))));
            put(static_cast<uint32_t>(static_cast<int16_t>(g.ld16(edge + 2u))));
            put(static_cast<uint32_t>(static_cast<int16_t>(g.ld16(edge + 4u))));
            put(g.ld16(edge + 6u));
            put(static_cast<uint32_t>(static_cast<int32_t>(g.ld32(edge + 8u) - base) >> 2));
        }
    }
    if (g.ld32(mesh + 0x7Cu) != 0)
    {
        const uint32_t base = g.ld32(mesh + 0xCu);
        uint32_t plane = g.ld32(mesh + 0x24u);
        for (uint32_t k = 0; k == 0 || k < g.ld32(mesh + 0x7Cu); ++k, plane += 4u)
            put(static_cast<uint32_t>(static_cast<int32_t>((g.ld32(plane) - base) * 0xAAAAAAABu) >> 5));
    }
    g.st32(out, block);
    std::memcpy(&ctx->r[16], saved, 8 * sizeof(uint64_t));
    setReg64(ctx, 31, ra);
    setReg(ctx, 2, at);
    retVoid(ctx);
}
} // namespace fn_002d1870

// ===== 0x2D1D10 UnpackCollisionMesh (was 002d1d10_UnpackCollisionMesh.cpp) =====
// 0x2D1D10 UnpackCollisionMesh(object, planes, words): builds an object's collision mesh from the word stream that
// PackCollisionMesh (0x2D1870) writes. Returns the number of words read.
//   0x2AA1C8(object, 0x6AEB90, words) first. The mesh (0xB0 bytes) comes from the alloc hook +0x114 (1, 0xB0,
//   0x30900) and goes to object +0x40, with object +0x44 = 0x2D26B0; mesh +0xC gets a cleared 0x60-byte matrix
//   (0x2B4AD0(0x60, 0x10, 0x30900), 0x3124F4(m, 0, 0x60)), +0x10 / +0x74 = 1, +0x70 = 0, +0x80 / +0x84 = -1.0f.
//   0x2B4B40(the matrix), and mesh +0xC = planes.
//   The header: word 0 goes to +0x10; with its bit 28 set word 1 replaces it and the rest of word 0 is the version.
//   Then object +0x44 = 0x2D26B0 or 0 (the next word), +0x0 (3 words), +0x1C, +0x2C, +0x30 / +0x32 / +0x34 / +0x36
//   (16 bits from each word), +0x3C (3), +0x48, +0x50 (3), +0x60 (3), +0x70, +0x74, +0x78 (edges), +0x7C (planes);
//   from version 1 also +0x80, +0x84, +0x88 (3), +0x94 (3), +0xA0 (4). A version of 2 or more stops there.
//   Arrays from the alloc hook +0x108 (size, 0x30900): +0x18 and +0x14 (+0x1C + 1 words each), +0x20 (edges * 0xC),
//   +0x24 (planes * 4), +0x28 ((+0x10 + 31) / 32 words). +0x18 gets the next words; +0x14 entries are +0x20 + word *
//   0xC; each edge (0xC) four 16-bit values and +0x24 + word * 4; each plane entry +0xC + word * 0x60. +0x38 = +0x24.
// The game copies the arrays four (the edges two) at a time; a count with its top bit set runs on, as there.
// 0x90-byte frame: ra +0, s7..s0 +0x10..+0x80.
#include "ps2x_decomp.h"
namespace fn_002d1d10 {
PS2X_DECOMP(0x2D1D10, UnpackCollisionMesh, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = reg(ctx, 4), planes = reg(ctx, 5), words = reg(ctx, 6);
    Frame f(ctx, 0x90);
    const uint32_t sp = f.at(0);
    uint64_t saved[16]; // s0-s7
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    const int slotOf[8] = {0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20, 0x10}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg(ctx, 2); };
    constexpr uint32_t kHooks = 0x730FC8u; // +0x108 alloc, +0x114 alloc (count, size, tag)
    constexpr uint32_t kHasMesh = 0x2D26B0u;
    const auto finish = [&](uint32_t result) {
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg(ctx, 2, result);
        retVoid(ctx);
    };

    setReg(ctx, 5, 0x6AEB90u);
    fn(0x2AA1C8u);
    setReg(ctx, 4, 1);
    setReg(ctx, 5, 0xB0u);
    setReg(ctx, 6, 0x30900u);
    const uint32_t made = fn(g.ld32(kHooks + 0x114u));
    g.st32(object + 0x40u, made);
    g.st32(object + 0x44u, kHasMesh);
    setReg(ctx, 4, 0x60u);
    setReg(ctx, 5, 0x10u);
    setReg(ctx, 6, 0x30900u);
    fn(0x2B4AD0u);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0x60u);
    g.st32(made + 0xCu, reg(ctx, 2));
    fn(0x3124F4u);
    g.st32(made + 0x74u, 1);
    g.stf(made + 0x84u, -1.0f);
    g.st32(made + 0x10u, 1);
    g.st32(made + 0x70u, 0);
    g.stf(made + 0x80u, -1.0f);
    const uint32_t mesh = g.ld32(object + 0x40u);
    setReg(ctx, 4, g.ld32(mesh + 0xCu));
    fn(0x2B4B40u);

    uint32_t at = 1; // words read
    const auto word = [&](uint32_t k) { return g.ld32(words + k * 4u); };
    const auto next = [&]() { return word(at++); };
    const auto copyWords = [&](uint32_t to, uint32_t n) { // (the game reads the first two words together)
        for (uint32_t w = 0; w < n; ++w)
            g.st32(mesh + to + w * 4u, word(at + w));
        at += n;
    };
    const uint32_t head = word(0);
    g.st32(mesh + 0xCu, planes);
    g.st32(mesh + 0x10u, head);
    uint32_t version = 0;
    if ((head & 0x10000000u) != 0)
    {
        g.st32(mesh + 0x10u, word(1));
        at = 2;
        version = head & 0xEFFFFFFFu;
    }
    const uint32_t k = at; // the record after the header
    g.st32(object + 0x44u, next() != 0 ? kHasMesh : 0u);
    copyWords(0x0, 3);
    g.st32(mesh + 0x1Cu, next());
    g.st32(mesh + 0x2Cu, next());
    g.st16(mesh + 0x30u, g.ld16(words + at++ * 4u));
    g.st16(mesh + 0x32u, g.ld16(words + at++ * 4u));
    g.st16(mesh + 0x34u, g.ld16(words + at++ * 4u));
    g.st16(mesh + 0x36u, g.ld16(words + at++ * 4u));
    copyWords(0x3C, 3);
    g.st32(mesh + 0x48u, next());
    copyWords(0x50, 3);
    copyWords(0x60, 3);
    {
        const uint32_t w70 = next(), w74 = next();
        g.st32(mesh + 0x74u, w74);
        g.st32(mesh + 0x70u, w70);
    }
    g.st32(mesh + 0x78u, next());
    g.st32(mesh + 0x7Cu, next());
    if (version != 0)
    {
        g.st32(mesh + 0x80u, next());
        g.st32(mesh + 0x84u, next());
        copyWords(0x88, 3);
        copyWords(0x94, 3);
        copyWords(0xA0, 4);
    }
    if (version >= 2u)
    {
        ctx->f[0] = g.ldf(mesh + 0x84u); // (the last word the game moved through f0)
        return finish(at);
    }
    // what the reading left in a2-t3 (seen by the first alloc)
    const auto at4 = [&](uint32_t i) { return words + i * 4u; };
    setReg(ctx, 6, at4(k + 20u));
    if (version != 0)
    {
        setReg64(ctx, 7, g.ld64(at4(k + 29u)));
        setReg(ctx, 8, word(k + 31u));
    }
    else
    {
        setReg(ctx, 7, at4(k + 17u));
        setReg(ctx, 8, word(k + 19u));
    }
    setReg(ctx, 9, word(k + 16u));
    setReg(ctx, 10, at4(k + 14u));
    setReg(ctx, 11, version);

    // count elements through the game's unrolled loop (by: 4 or 2; exactly count for a count below 0x80000000)
    const auto unrolled = [&](uint32_t count, uint32_t by, const auto &body) {
        uint32_t k = 0;
        if (static_cast<int32_t>(count) <= 0)
            body(k++);
        else
        {
            for (uint32_t r = count % by; r != 0; --r)
                body(k++);
            if (count % by == 0)
                for (uint32_t q = 0; q < by; ++q)
                    body(k++);
        }
        while (k < count)
            for (uint32_t q = 0; q < by; ++q)
                body(k++);
    };
    const auto alloc = [&](uint32_t size, bool inA2 = false) {
        const uint32_t hook = g.ld32(kHooks + 0x108u);
        if (inA2)
            setReg(ctx, 6, hook);
        setReg(ctx, 4, size);
        setReg(ctx, 5, 0x30900u);
        return fn(hook);
    };
    const uint32_t verts = g.ld32(mesh + 0x1Cu) + 1u;
    g.st32(mesh + 0x18u, alloc(verts << 2));
    g.st32(mesh + 0x14u, alloc(verts << 2, true));
    g.st32(mesh + 0x20u, alloc(g.ld32(mesh + 0x78u) * 0xCu, true));
    g.st32(mesh + 0x24u, alloc(g.ld32(mesh + 0x7Cu) << 2));
    g.st32(mesh + 0x28u, alloc(((g.ld32(mesh + 0x10u) + 0x1Fu) >> 5) << 2));
    if (verts != 0)
    {
        const uint32_t to = g.ld32(mesh + 0x18u), from = at;
        unrolled(verts, 4, [&](uint32_t k) { g.st32(to + k * 4u, word(from + k)); ++at; });
    }
    if (verts != 0)
    {
        const uint32_t to = g.ld32(mesh + 0x14u), from = at;
        unrolled(verts, 4, [&](uint32_t k) {
            g.st32(to + k * 4u, g.ld32(mesh + 0x20u) + word(from + k) * 0xCu);
            ++at;
        });
    }
    const uint32_t edges = g.ld32(mesh + 0x78u);
    if (edges != 0)
    {
        const uint32_t to = g.ld32(mesh + 0x20u), from = at;
        unrolled(edges, 2, [&](uint32_t k) {
            const uint32_t edge = to + k * 0xCu, w = from + k * 5u;
            const uint32_t base = g.ld32(mesh + 0x24u);
            for (uint32_t c = 0; c < 4; ++c)
                g.st16(edge + c * 2u, g.ld16(words + (w + c) * 4u));
            g.st32(edge + 8u, base + (word(w + 4u) << 2));
            at += 5;
        });
    }
    const uint32_t planeCount = g.ld32(mesh + 0x7Cu);
    if (planeCount != 0)
    {
        const uint32_t to = g.ld32(mesh + 0x24u), from = at;
        unrolled(planeCount, 4, [&](uint32_t k) {
            g.st32(to + k * 4u, g.ld32(mesh + 0xCu) + word(from + k) * 0x60u);
            ++at;
        });
    }
    g.st32(mesh + 0x38u, g.ld32(mesh + 0x24u));
    finish(at);
}
} // namespace fn_002d1d10

// ===== 0x2D2588 ReleaseEffectData (was 002d2588_ReleaseEffectData.cpp) =====
// 0x2D2588 ReleaseEffectData (fx): drops one use (+0x74) of the data e = fx->+0x40; at the last one frees its +0x10 0x60-byte models at +0xC
// (0x2A9C38 each), the array (0x2B4B40), the buffers +0x14, +0x18, +0x24, +0x20, +0x28 (only when +0x14 is set) and e itself
// with the free hook at 0x7310D4, and clears fx->+0x40; returns 1
#include "decomp_d.h"
namespace fn_002d2588 {
PS2X_DECOMP(0x2D2588, ReleaseEffectData, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fx = arg(ctx, 0);
    const uint32_t e = g.ld32(fx + 0x40);
    const uint32_t uses = g.ld32(e + 0x74);
    g.st32(e + 0x74, uses - 1);
    if (uses >= 2)
    {
        ret(ctx, 1);
        return;
    }
    for (uint32_t i = 0; i < g.ld32(e + 0x10); ++i)
        jal(rdram, ctx, runtime, 0x2A9C38u, {g.ld32(e + 0xC) + i * 0x60});
    jal(rdram, ctx, runtime, 0x2B4B40u, {g.ld32(e + 0xC)});
    const uint32_t hook = 0x730FC8u + 0x10C;
    if (g.ld32(e + 0x14) != 0)
        for (uint32_t field : {0x14u, 0x18u, 0x24u, 0x20u, 0x28u})
            jal(rdram, ctx, runtime, g.ld32(hook), {g.ld32(e + field)});
    jal(rdram, ctx, runtime, g.ld32(hook), {e});
    g.st32(fx + 0x40, 0);
    ret(ctx, 1);
}
} // namespace fn_002d2588

// ===== 0x2D2698 GetDataFields (was 002d2698_GetDataFields.cpp) =====
// 0x2D2698 GetDataFields (obj, &first): *first = obj->+0x40->+0xC; returns obj->+0x40->+0x10 (the pointer read again)
#include "decomp_d.h"
namespace fn_002d2698 {
PS2X_DECOMP(0x2D2698, GetDataFields, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(arg(ctx, 1), g.ld32(g.ld32(obj + 0x40) + 0xC));
    ret(ctx, g.ld32(g.ld32(obj + 0x40) + 0x10));
}
} // namespace fn_002d2698

// ===== 0x2D26B0 ForwardData2D12B0 (was 002d26b0_ForwardData2D12B0.cpp) =====
// 0x2D26B0 ForwardData2D12B0 (obj, b, unused, d): returns 0x2D12B0(obj->+0x40, b, d, d)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002d26b0 {
PS2X_DECOMP(0x2D26B0, ForwardData2D12B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2D12B0u, {g.ld32(arg(ctx, 0) + 0x40), arg(ctx, 1), arg(ctx, 3)})), retVoid(ctx));
}
} // namespace fn_002d26b0

// ===== 0x2D26D0 GetData3C (was 002d26d0_GetData3C.cpp) =====
// 0x2D26D0 GetData3C (obj, out): copies 16 bytes from obj->+0x40 + 0x3C to out (two unaligned doublewords, both read first); returns out
#include "decomp_d.h"
namespace fn_002d26d0 {
PS2X_DECOMP(0x2D26D0, GetData3C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = g.ld32(arg(ctx, 0) + 0x40) + 0x3C, out = arg(ctx, 1);
    const uint64_t lo = g.ldu64(src), hi = g.ldu64(src + 8);
    g.stu64(out, lo);
    g.stu64(out + 8, hi);
    ret(ctx, out);
}
} // namespace fn_002d26d0

// ===== 0x2D2700 GetEffectBoundsA (was 002d2700_GetEffectBoundsA.cpp) =====
// 0x2D2700 GetEffectBoundsA (fx, &box, &centre): with e = fx->+0x40, a negative radius e->+0x84 is first worked out with
// 0x2D5A30(e->+0xC, e->+0x10, e + 0x94, e + 0x88, t0 = 0); then box = the 28 bytes at e + 0x94,
// centre = the 12 at e + 0x88; returns the radius
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002d2700 {
PS2X_DECOMP(0x2D2700, GetEffectBoundsA, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t box = arg(ctx, 1), centre = arg(ctx, 2);
    const uint32_t e = g.ld32(arg(ctx, 0) + 0x40);
    if (lt_s(g.ldf(e + 0x84), 0.0f))
    {
        setReg(ctx, 8, 0);
        jal(rdram, ctx, runtime, 0x2D5A30u, {g.ld32(e + 0xC), g.ld32(e + 0x10), e + 0x94, e + 0x88});
        g.stf(e + 0x84, ctx->f[0]);
    }
    const uint64_t b0 = g.ldu64(e + 0x94), b1 = g.ldu64(e + 0x9C), b2 = g.ldu64(e + 0xA4);
    const uint32_t b3 = g.ld32(e + 0xAC);
    g.stu64(box, b0);
    g.stu64(box + 8, b1);
    g.stu64(box + 0x10, b2);
    g.st32(box + 0x18, b3);
    const uint64_t c0 = g.ldu64(e + 0x88);
    const uint32_t c1 = g.ld32(e + 0x90);
    g.stu64(centre, c0);
    g.st32(centre + 8, c1);
    ctx->f[0] = g.ldf(e + 0x84);
    setReg64(ctx, 2, c0);
    retVoid(ctx);
}
} // namespace fn_002d2700

// ===== 0x2D27C0 GetTransformedPair (was 002d27c0_GetTransformedPair.cpp) =====
// 0x2D27C0 GetTransformedPair (obj, matrix, unused, out): copies two quadwords from obj->+0x40 + 0x50 to out, then, when matrix
// != 0, 0x2B3678(out, out, matrix); returns out
#include "decomp_d.h"
namespace fn_002d27c0 {
PS2X_DECOMP(0x2D27C0, GetTransformedPair, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t src = g.ld32(arg(ctx, 0) + 0x40) + 0x50, out = arg(ctx, 3);
    const uint64_t matrix = reg64(ctx, 5);
    for (uint32_t o = 0; o < 0x20; o += 0x10)
    {
        const uint32_t s = (src + o) & ~0xFu, d = (out + o) & ~0xFu;
        const uint64_t lo = g.ld64(s), hi = g.ld64(s + 8);
        g.st64(d, lo);
        g.st64(d + 8, hi);
    }
    if (matrix != 0)
        jal(rdram, ctx, runtime, 0x2B3678u, {out, out, static_cast<uint32_t>(matrix)});
    ret(ctx, out);
}
} // namespace fn_002d27c0

// ===== 0x2D2810 ReturnThirdArg2D2810 (was 002d2810_ReturnThirdArg2D2810.cpp) =====
// 0x2D2810 ReturnThirdArg2D2810 (a, b, c): returns c (a pass-through handler)
#include "decomp_d.h"
namespace fn_002d2810 {
PS2X_DECOMP(0x2D2810, ReturnThirdArg2D2810, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, arg(ctx, 2));
}
} // namespace fn_002d2810

// ===== 0x2D2818 ReturnFalse2D2818 (was 002d2818_ReturnFalse2D2818.cpp) =====
// 0x2D2818 ReturnFalse2D2818 (): an empty handler: returns 0
#include "decomp_d.h"
namespace fn_002d2818 {
PS2X_DECOMP(0x2D2818, ReturnFalse2D2818, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0);
}
} // namespace fn_002d2818

// ===== 0x2D2820 ReturnFalse2D2820 (was 002d2820_ReturnFalse2D2820.cpp) =====
// 0x2D2820 ReturnFalse2D2820 (): an empty handler: returns 0
#include "decomp_d.h"
namespace fn_002d2820 {
PS2X_DECOMP(0x2D2820, ReturnFalse2D2820, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0);
}
} // namespace fn_002d2820

// ===== 0x2D2828 ReturnFalse2D2828 (was 002d2828_ReturnFalse2D2828.cpp) =====
// 0x2D2828 ReturnFalse2D2828 (): an empty handler: returns 0
#include "decomp_d.h"
namespace fn_002d2828 {
PS2X_DECOMP(0x2D2828, ReturnFalse2D2828, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0);
}
} // namespace fn_002d2828

// ===== 0x2D2830 GetEffectRadius (was 002d2830_GetEffectRadius.cpp) =====
// 0x2D2830 GetEffectRadius (fx): the cached radius e->+0x80 of e = fx->+0x40 when positive; else works it out over its models (+0xC array of
// 0x60-byte models, +0x10 count) as the smallest positive class +0x24 slot (model) + 2 * model->+0x4C below the start value at
// gp-0x7D7C, caches and returns it
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002d2830 {
PS2X_DECOMP(0x2D2830, GetEffectRadius, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t e = g.ld32(arg(ctx, 0) + 0x40);
    const float cached = g.ldf(e + 0x80);
    if (lt_s(0.0f, cached))
    {
        ctx->f[0] = cached;
        retVoid(ctx);
        return;
    }
    float best = g.ldf(0x6BB070u - 0x7D7Cu);
    for (uint32_t i = 0; i < g.ld32(e + 0x10); ++i)
    {
        const uint32_t model = g.ld32(e + 0xC) + i * 0x60;
        jal(rdram, ctx, runtime, g.ld32(g.ld32(model + 0x5C) + 0x24), {model});
        const float r = g.ldf(g.ld32(e + 0xC) + i * 0x60 + 0x4C);
        ctx->f[1] = add_s(r, r);
        ctx->f[0] = add_s(ctx->f[0], ctx->f[1]);
        if (lt_s(0.0f, ctx->f[0]) && lt_s(ctx->f[0], best))
            best = ctx->f[0];
    }
    g.stf(e + 0x80, best);
    ctx->f[0] = best;
    ret(ctx, 0); // v0 is left holding the loop test (0)
}
} // namespace fn_002d2830

// ===== 0x2D2908 ReturnFalse2D2908 (was 002d2908_ReturnFalse2D2908.cpp) =====
// 0x2D2908 ReturnFalse2D2908 (): an empty handler: returns 0
#include "decomp_d.h"
namespace fn_002d2908 {
PS2X_DECOMP(0x2D2908, ReturnFalse2D2908, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0);
}
} // namespace fn_002d2908

// ===== 0x2D2910 CollectBoxPairs (was 002d2910_CollectBoxPairs.cpp) =====
// 0x2D2910 CollectBoxPairs(self, items, count, mask): appends to the pair list (self +4: used +0x84, capacity +0x88,
// records +0x80, 0x14 bytes each) every pair of one of self's objects (array +8, count +0xC; empty slots skipped)
// and one of the count items whose boxes are within the tolerance of each other. The object's box comes from
// 0x2A9CC0(object, 0, 0, box) (min +0, max +0x10 on the stack), the item's from 0x2AD2E0(item +0x24, item, box2)
// (+0x20 / +0x30; skipped when it returns 0). With a mask, an item is skipped when the mask's bit
// (0x2AD5C8(item +0x24, item) * mask +4 + object +0x5A) is set (bit words from mask +0xC). The boxes pass unless
// one of max - other min (x, y, z, both ways) is above the tolerance (the float at *(self +0) + 0xC014). A record
// gets the 8 bytes object / 0xFFFF / (two stack bytes, as the game copies them), the item +8, 0x8000 (halfword)
// +0xC and 0 +0x10. Returns the number of records added; 0 at once when the list is already full, and it stops
// when the list fills.
// 0x100-byte frame: box +0, box2 +0x20, the record's head +0x40, items +0x50, count +0x54, the first used +0x58,
// mask +0xC +0x5C, ra +0x60, fp +0x70, s7..s0 +0x80..+0xF0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002d2910 {
PS2X_DECOMP(0x2D2910, CollectBoxPairs, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = reg(ctx, 4), mask = reg(ctx, 7);
    Frame f(ctx, 0x100);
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
    const auto finish = [&](uint32_t result) {
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg(ctx, 2); };
    g.st32(sp + 0x50u, reg(ctx, 5));
    g.st32(sp + 0x54u, reg(ctx, 6));
    const uint32_t list = g.ld32(self + 4u);
    const uint32_t first = g.ld32(list + 0x84u);
    g.st32(sp + 0x58u, first);
    if (!(g.ld32(sp + 0x58u) < g.ld32(list + 0x88u)))
        return finish(0);
    const uint32_t box = sp, box2 = sp + 0x20u, head = sp + 0x40u;
    const auto done = [&]() { return finish(g.ld32(list + 0x84u) - g.ld32(sp + 0x58u)); };
    const bool any = g.ld32(self + 0xCu) != 0;
    setReg(ctx, 5, g.ld32(self + 8u));
    if (!any)
        return done();
    for (uint32_t o = 0, slot = reg(ctx, 5); o < g.ld32(self + 0xCu); ++o, slot += 4u)
    {
        const uint32_t object = g.ld32(slot);
        setReg(ctx, 5, 0xFFFFu);
        if (object == 0)
            continue;
        g.st16(head + 4u, 0xFFFFu);
        g.st32(head, object);
        setReg(ctx, 4, object);
        setReg(ctx, 5, 0);
        setReg(ctx, 6, 0);
        setReg(ctx, 7, box);
        fn(0x2A9CC0u);
        setReg(ctx, 6, g.ld32(sp + 0x54u));
        if (g.ld32(sp + 0x54u) == 0)
            continue;
        const uint32_t items = g.ld32(sp + 0x50u);
        g.st32(sp + 0x5Cu, mask + 0xCu);
        for (uint32_t i = 0, at = items; i < g.ld32(sp + 0x54u); ++i, at += 4u)
        {
            setReg(ctx, 5, g.ld32(at));
            if (mask != 0)
            {
                setReg(ctx, 4, g.ld32(g.ld32(at) + 0x24u));
                const uint32_t kind = fn(0x2AD5C8u);
                const uint32_t bit = kind * g.ld32(mask + 4u) + g.ld16(g.ld32(slot) + 0x5Au);
                setReg(ctx, 4, g.ld32(sp + 0x5Cu) + (bit >> 5) * 4u);
                setReg(ctx, 5, g.ld32(sp + 0x5Cu));
                if ((g.ld32(reg(ctx, 4)) & (1u << (bit & 31u))) != 0)
                    continue;
            }
            const uint32_t item = g.ld32(at);
            setReg(ctx, 5, item);
            setReg(ctx, 4, g.ld32(item + 0x24u));
            setReg(ctx, 6, box2);
            if (fn(0x2AD2E0u) == 0)
                continue;
            setReg(ctx, 6, 0x8000u);
            const float tolerance = g.ldf(g.ld32(g.ld32(self)) + 0xC014u);
            // (f0 keeps the last difference, as in the game)
            const auto apart = [&](uint32_t maxAt, uint32_t minAt) {
                ctx->f[0] = sub_s(g.ldf(maxAt), g.ldf(minAt));
                return lt_s(tolerance, ctx->f[0]);
            };
            bool far = false;
            for (uint32_t c = 0; c < 3 && !far; ++c)
                far = apart(box + 0x10u + c * 4u, box2 + c * 4u) || apart(box2 + 0x10u + c * 4u, box + c * 4u);
            if (far)
                continue;
            const uint32_t k = g.ld32(list + 0x84u);
            setReg(ctx, 5, 0x14u);
            g.st32(list + 0x84u, k + 1u);
            const uint32_t rec = g.ld32(list + 0x80u) + k * 0x14u;
            const uint32_t w0 = g.ld32(head), w1 = g.ld32(head + 4u);
            g.st32(rec, w0);
            g.st32(rec + 4u, w1);
            g.st32(rec + 0x10u, 0);
            g.st16(rec + 0xCu, 0x8000u);
            g.st32(rec + 8u, g.ld32(at));
            setReg(ctx, 4, g.ld32(list + 0x84u));
            if (g.ld32(list + 0x84u) == g.ld32(list + 0x88u))
                return done();
        }
    }
    done();
}
} // namespace fn_002d2910

// ===== 0x2D2BB0 FillNodeLists2D2BB0 (was 002d2bb0_FillNodeLists2D2BB0.cpp) =====
// 0x2D2BB0 FillNodeLists2D2BB0 (obj): for each of obj's +0xC8 0x28-byte entries (+0xD4) without bit 0 of +0x18, takes the pool +4 of obj's
// +0x70 (its +0x84 cleared) and, while the pool's used count +0x90 is under its size +0x94, prepares the entry
// (0x2D2910(obj +0x70, entry +0, entry +0xC, the word at (pool +0x70 -> +0 -> +0) + 0xC018)) and asks 0x2C4B30(pool, +0x80,
// +0x84, the next free 0xE0-byte node at +0x8C, the nodes left) how many to take. Those nodes are pushed onto the list
// +4 of the pool's own entry i (pool +0xD4, links at node +0xDC) and +0x90 grows by the count. Returns obj
#include "decomp_d.h"
namespace fn_002d2bb0 {
PS2X_DECOMP(0x2D2BB0, FillNodeLists2D2BB0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    for (uint32_t i = 0; i < g.ld32(obj + 0xC8); ++i)
    {
        if (g.ld32(g.ld32(obj + 0xD4) + i * 0x28 + 0x18) & 1)
            continue;
        const uint32_t owner = g.ld32(obj + 0x70);
        const uint32_t pool = g.ld32(owner + 4);
        g.st32(pool + 0x84, 0);
        if (!(g.ld32(pool + 0x90) < g.ld32(pool + 0x94)))
            continue;
        const uint32_t entry = g.ld32(pool + 0xD4) + i * 0x28;
        const uint32_t word = g.ld32(g.ld32(g.ld32(g.ld32(pool + 0x70) + 0)) + 0x8000 + 0x4018);
        jal(rdram, ctx, runtime, 0x2D2910u, {owner, g.ld32(entry + 0), g.ld32(entry + 0xC), word});
        const uint32_t used = g.ld32(pool + 0x90);
        jal(rdram, ctx, runtime, 0x2C4B30u, {pool, g.ld32(pool + 0x80), g.ld32(pool + 0x84), g.ld32(pool + 0x8C) + used * 0xE0, g.ld32(pool + 0x94) - used});
        const uint64_t count64 = reg64(ctx, 2);
        const uint32_t count = static_cast<uint32_t>(count64);
        setReg64(ctx, 11, count64); // t3: the count, still there at the next 0x2D2910 call (which compares a0-t3)
        if (count64 == 0)
            continue;
        // the game unrolls this 4 times; a "negative" count (2^31 or more) enters the unrolled body with the node base taken
        // from +0x90 instead of +0x8C for the first node
        const uint32_t base90 = g.ld32(pool + 0x90);
        uint32_t offset = base90 * 0xE0, taken = 0;
        if (static_cast<int64_t>(count64) <= 0)
        {
            g.st32(offset + base90 + 0xDC, g.ld32(entry + 4));
            g.st32(entry + 4, g.ld32(pool + 0x8C) + offset);
            offset += 0xE0;
            taken = 1;
        }
        auto push = [&]() {
            g.st32(g.ld32(pool + 0x8C) + offset + 0xDC, g.ld32(entry + 4));
            g.st32(entry + 4, g.ld32(pool + 0x8C) + offset);
            offset += 0xE0; };
        if (taken == 0)
            for (; taken < count; ++taken)
                push();
        else
            while (taken < count) // then whole groups of 4, as the unrolled loop does
            {
                for (int k = 0; k < 4; ++k)
                    push();
                taken += 4;
            }
        setReg(ctx, 8, offset);
        setReg(ctx, 9, taken);
        setReg(ctx, 10, 0);
        g.st32(pool + 0x90, g.ld32(pool + 0x90) + count);
    }
    ret(ctx, obj);
}
} // namespace fn_002d2bb0

// ===== 0x2D2E08 BeginAndRunEffect (was 002d2e08_BeginAndRunEffect.cpp) =====
// 0x2D2E08 BeginAndRunEffect (fx, a1, a2, a3, t0, t1, t2): fx->+0x84 = 0; 0x2D2910(fx->+0x70, a1, a2, the word 0xC018 into the bank
// fx->+0x70->+0->+0, t3 = 0x8000), then 0x2CB858(fx, fx->+0x80, fx->+0x84, a3, t0, t1, t2); returns 1
#include "decomp_d.h"
namespace fn_002d2e08 {
PS2X_DECOMP(0x2D2E08, BeginAndRunEffect, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t fx64 = reg64(ctx, 4), a3 = reg64(ctx, 7), t0 = reg64(ctx, 8), t1 = reg64(ctx, 9), t2 = reg64(ctx, 10);
    const uint32_t fx = static_cast<uint32_t>(fx64);
    g.st32(fx + 0x84, 0);
    const uint32_t src = g.ld32(fx + 0x70);
    const uint32_t bank = g.ld32(g.ld32(src)) + 0x8000u;
    setReg(ctx, 4, src);
    setReg(ctx, 7, g.ld32(bank + 0x4018));
    setReg(ctx, 11, 0x8000);
    jal(rdram, ctx, runtime, 0x2D2910u);
    setReg64(ctx, 4, fx64);
    setReg(ctx, 5, g.ld32(fx + 0x80));
    setReg(ctx, 6, g.ld32(fx + 0x84));
    setReg64(ctx, 7, a3);
    setReg64(ctx, 8, t0);
    setReg64(ctx, 9, t1);
    setReg64(ctx, 10, t2);
    jal(rdram, ctx, runtime, 0x2CB858u);
    ret(ctx, 1);
}
} // namespace fn_002d2e08

// ===== 0x2D2EA0 TriangleBoundingSphere (was 002d2ea0_TriangleBoundingSphere.cpp) =====
// 0x2D2EA0 TriangleBoundingSphere(triangle, sphere): a sphere around a triangle (corners +0, +0x10, +0x20; a margin
// at +0x4C). The centre (sphere +0..+8) is the corners' sum times gp-0x7D78 (1/3); the radius (+0xC) is the
// distance to the furthest corner plus the margin. Returns the sphere. The game finds the furthest corner by
// comparing the negated squared distances (kept on its 0x10-byte frame; a tie keeps the earlier corner) and picks
// it with the lookup 0x21312300 >> bits & 3 (NaNs can make that 3, the frame word after them), then sqrt.s.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002d2ea0 {
PS2X_DECOMP(0x2D2EA0, TriangleBoundingSphere, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tri = reg(ctx, 4), sphere = reg(ctx, 5);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    // the sum, stored as it goes (x and y twice)
    float x = add_s(g.ldf(tri), g.ldf(tri + 0x10u));
    g.stf(sphere, x);
    float y = add_s(g.ldf(tri + 4u), g.ldf(tri + 0x14u));
    g.stf(sphere + 4u, y);
    float z = add_s(g.ldf(tri + 8u), g.ldf(tri + 0x18u));
    g.stf(sphere + 8u, z);
    x = add_s(x, g.ldf(tri + 0x20u));
    g.stf(sphere, x);
    y = add_s(y, g.ldf(tri + 0x24u));
    g.stf(sphere + 4u, y);
    z = add_s(z, g.ldf(tri + 0x28u));
    const float third = g.ldf(gp - 0x7D78u);
    z = mul_s(z, third);
    x = mul_s(x, third);
    y = mul_s(y, third);
    g.stf(sphere + 8u, z);
    g.stf(sphere, x);
    g.stf(sphere + 4u, y);
    float negDist[3];
    for (uint32_t c = 0; c < 3; ++c)
    {
        const uint32_t corner = tri + c * 0x10u;
        const float dx = sub_s(x, g.ldf(corner)), dy = sub_s(y, g.ldf(corner + 4u)), dz = sub_s(z, g.ldf(corner + 8u));
        negDist[c] = neg_s(add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), mul_s(dz, dz)));
        g.stf(sp + c * 4u, negDist[c]);
    }
    uint32_t bits = 0;
    if (lt_s(negDist[1], negDist[0]))
        bits = 0x10;
    if (lt_s(negDist[2], negDist[0]))
        bits |= 8;
    if (lt_s(negDist[2], negDist[1]))
        bits |= 4;
    const uint32_t furthest = static_cast<uint32_t>(static_cast<int32_t>(0x21312300) >> bits) & 3u;
    setReg(ctx, 3, sp + furthest * 4u); // v1
    ctx->f[0] = add_s(sqrt_s(neg_s(g.ldf(sp + furthest * 4u))), g.ldf(tri + 0x4Cu));
    g.stf(sphere + 0xCu, ctx->f[0]);
    setReg(ctx, 2, sphere);
    retVoid(ctx);
}
} // namespace fn_002d2ea0

// ===== 0x2D3020 TriangleBounds (was 002d3020_TriangleBounds.cpp) =====
// 0x2D3020 TriangleBounds(points, matrix, unused, box): the box of three points (+0, +0x10, +0x20), rotated by
// matrix (rows +0 / +0x10 / +0x20) and moved by its position (+0x30) into the frame first unless matrix is 0
// or points itself. For each axis the three values are ordered with three compares into a 5-bit code
// (0x10: p1 < p0, 8: p2 < p0, 4: p2 < p1); the 2-bit fields of 0x00321312 / 0x21312300 / 0x12300321 at that
// code give the largest / smallest / middle point, the largest going to box + 0 and the smallest to box +0x10.
// When the margin at points +0x4C is above 0 the box grows by it on every side. Returns box.
// No calls; leaves the registers as the game does (t0 the points used, t3 the pointer table, f0..f7 the last
// values). 0x90-byte frame: the moved points +0..+0x28 (the margin +0x30..+0x38), the rotated ones
// +0x40..+0x68, the last indices +0x70 / +0x74 / +0x78 and the table of the three points +0x80..+0x88.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002d3020 {
PS2X_DECOMP(0x2D3020, TriangleBounds, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t pointsReg = reg64(ctx, 4), matrixReg = reg64(ctx, 5);
    const uint32_t points = static_cast<uint32_t>(pointsReg);
    const uint32_t matrix = static_cast<uint32_t>(matrixReg);
    const uint64_t boxReg = reg64(ctx, 7);
    const uint32_t box = static_cast<uint32_t>(boxReg);
    const uint32_t sp = reg(ctx, 29) - 0x90u;

    uint32_t p = points;
    uint64_t pReg = pointsReg;
    if (matrixReg != 0 && matrixReg != pointsReg)
    {
        for (uint32_t row = 0; row < 3u; ++row)
        {
            const float x = g.ldf(points + row * 0x10u), y = g.ldf(points + row * 0x10u + 4u);
            const float z = g.ldf(points + row * 0x10u + 8u);
            float v[3];
            for (uint32_t k = 0; k < 3u; ++k)
                v[k] = add_s(add_s(mul_s(x, g.ldf(matrix + k * 4u)), mul_s(y, g.ldf(matrix + 0x10u + k * 4u))),
                             mul_s(z, g.ldf(matrix + 0x20u + k * 4u)));
            for (uint32_t k = 0; k < 3u; ++k)
                g.stf(sp + 0x40u + row * 0x10u + k * 4u, v[k]);
            for (uint32_t k = 0; k < 3u; ++k)
                g.stf(sp + row * 0x10u + k * 4u, add_s(v[k], g.ldf(matrix + 0x30u + k * 4u)));
        }
        p = sp;
        pReg = sp;
    }
    const uint32_t table = sp + 0x80u;
    g.st32(table, p);
    g.st32(table + 4u, p + 0x10u);
    g.st32(table + 8u, p + 0x20u);
    const uint32_t kMax = 0x00321312u, kMin = 0x21312300u, kMid = 0x12300321u;

    float hi[3], lo[3];
    uint32_t maxIdx = 0, minIdx = 0, midIdx = 0;
    for (uint32_t k = 0; k < 3u; ++k)
    {
        const float a = g.ldf(p + k * 4u), b = g.ldf(p + 0x10u + k * 4u), c = g.ldf(p + 0x20u + k * 4u);
        uint32_t code = lt_s(b, a) ? 0x10u : 0u;
        if (lt_s(c, a))
            code |= 8u;
        if (lt_s(c, b))
            code |= 4u;
        minIdx = (kMin >> code) & 3u;
        maxIdx = (kMax >> code) & 3u;
        midIdx = (kMid >> code) & 3u;
        const uint32_t minPoint = g.ld32(table + minIdx * 4u), maxPoint = g.ld32(table + maxIdx * 4u);
        lo[k] = g.ldf(minPoint + k * 4u);
        if (k == 0)
        {
            g.st32(sp + 0x78u, maxIdx);
            g.stf(box + 0x10u, lo[k]);
            g.st32(sp + 0x74u, midIdx);
        }
        else
        {
            g.st32(sp + 0x74u, midIdx);
            g.stf(box + 0x10u + k * 4u, lo[k]);
            g.st32(sp + 0x78u, maxIdx);
        }
        hi[k] = g.ldf(maxPoint + k * 4u);
        g.st32(sp + 0x70u, minIdx);
        g.stf(box + k * 4u, hi[k]);
        if (k == 2u)
        {
            setReg(ctx, 6, minPoint);
            setReg(ctx, 4, table + maxIdx * 4u);
        }
    }

    // Registers as the game leaves them.
    setReg(ctx, 7, minIdx);
    setReg(ctx, 5, maxIdx);
    setReg(ctx, 3, midIdx);
    setReg64(ctx, 8, pReg);
    setReg64(ctx, 9, pointsReg);
    setReg(ctx, 10, kMid);
    setReg(ctx, 11, table);
    setReg(ctx, 12, kMax);
    setReg(ctx, 13, kMin);
    setReg64(ctx, 14, boxReg);
    setReg(ctx, 15, p + 0x10u);
    setReg(ctx, 24, p + 0x20u);
    ctx->f[7] = lo[0];
    ctx->f[6] = hi[0];
    ctx->f[5] = lo[1];
    ctx->f[2] = hi[1];
    ctx->f[4] = lo[2];
    ctx->f[1] = hi[2];
    const float margin = g.ldf(points + 0x4Cu);
    ctx->f[3] = margin;
    ctx->f[0] = 0.0f;
    if (lt_s(0.0f, margin))
    {
        g.stf(sp + 0x30u, margin);
        g.stf(sp + 0x34u, margin);
        g.stf(sp + 0x38u, margin);
        const float hx = add_s(hi[0], margin), hy = add_s(hi[1], margin);
        g.stf(box, hx);
        const float hz = add_s(hi[2], margin);
        g.stf(box + 4u, hy);
        g.stf(box + 8u, hz);
        const float lx = sub_s(lo[0], margin), lz = sub_s(lo[2], margin);
        g.stf(box + 0x10u, lx);
        const float ly = sub_s(lo[1], margin);
        g.stf(box + 0x18u, lz);
        g.stf(box + 0x14u, ly);
        ctx->f[0] = lx;
        ctx->f[2] = lz;
        ctx->f[1] = ly;
    }
    setReg64(ctx, 2, boxReg);
    retVoid(ctx);
}
} // namespace fn_002d3020

// ===== 0x2D3460 TriangleContact (was 002d3460_TriangleContact.cpp) =====
// 0x2D3460 TriangleContact(tri, flip, dir, out): picks the part of the triangle tri (points +0 / +0x10 / +0x20,
// the plane normal +0x30) that faces the direction dir. Each point's -(dir . p) goes to the frame and is ordered
// into a 5-bit code as in 0x2D3020 (the fields of 0x00321312 / 0x21312300 / 0x12300321 give the largest /
// smallest / middle one; the indices go to +0x18 / +0x10 / +0x14).
// - dir . normal above (gp-0x7D74) or below (gp-0x7D70): the whole face. out gets the normal (negated when
//   dir . normal < 0), the list at out+0x50 = out+0x10 gets the three points (p0, p1, p2; or p0, p2, p1 when
//   flip is 0 and the normal was kept, or flip is not 0 and it was negated), out+0x54 = 3 and out+0x56 = 0.
// - otherwise the edge from the middle point to the smallest one, normalized (0x2B4830), when dir . edge is
//   under 0.5: out gets dir - edge * (dir . edge), normalized, the list the two points (out+0x54 = 2) and
//   out+0x56 the halfword at 0x6AEC80 + 2 * the largest index. Else only the smallest point (out+0x54 = 1),
//   out gets dir and out+0x56 the halfword at 0x6AEC86 + 2 * the smallest index.
// Then out+0xC = dir . (the smallest point) and out is returned.
// 0x70-byte frame: the table of the three points +0..+8, the indices +0x10..+0x18, the projections
// +0x20..+0x28, the edge +0x30..+0x38, ra +0x40, s1 +0x50, s0 +0x60.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002d3460 {
namespace
{
void copy12(const ps2x_decomp::Guest &g, uint32_t to, uint32_t from)
{
    const uint64_t xy = g.ld64(from);
    const uint32_t z = g.ld32(from + 8u);
    g.st64(to, xy);
    g.st32(to + 8u, z);
}
}

PS2X_DECOMP(0x2D3460, TriangleContact, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t triReg = reg64(ctx, 4);
    const uint32_t tri = static_cast<uint32_t>(triReg);
    const uint64_t flip = reg64(ctx, 5);
    const uint32_t dir = reg(ctx, 6);
    const uint64_t outReg = reg64(ctx, 7);
    const uint32_t out = static_cast<uint32_t>(outReg);
    const uint32_t gp = reg(ctx, 28);
    Frame f(ctx, 0x70);
    const uint32_t sp = f.at(0);
    uint64_t saved[4]; // s0-s1
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    g.st64(sp + 0x60u, saved[0]);
    g.st64(sp + 0x68u, saved[1]);
    g.st64(sp + 0x50u, saved[2]);
    g.st64(sp + 0x58u, saved[3]);
    g.st64(sp + 0x40u, reg64(ctx, 31));
    setReg(ctx, 17, dir);
    setReg64(ctx, 16, outReg);

    const float dx = g.ldf(dir), dy = g.ldf(dir + 4u), dz = g.ldf(dir + 8u);
    float proj[3];
    for (uint32_t i = 0; i < 3u; ++i)
    {
        const uint32_t pt = tri + i * 0x10u;
        proj[i] = add_s(add_s(mul_s(dx, g.ldf(pt)), mul_s(dy, g.ldf(pt + 4u))), mul_s(dz, g.ldf(pt + 8u)));
    }
    const float nx = g.ldf(tri + 0x30u), ny = g.ldf(tri + 0x34u), nz = g.ldf(tri + 0x38u);
    ctx->f[12] = nz;
    g.st32(sp + 8u, tri + 0x20u);
    g.st32(sp, tri);
    g.st32(sp + 4u, tri + 0x10u);
    const float facing = add_s(add_s(mul_s(dx, nx), mul_s(dy, ny)), mul_s(dz, nz));
    for (uint32_t i = 0; i < 3u; ++i)
    {
        proj[i] = neg_s(proj[i]);
        g.stf(sp + 0x20u + i * 4u, proj[i]);
    }
    uint32_t code = lt_s(proj[1], proj[0]) ? 0x10u : 0u;
    if (lt_s(proj[2], proj[0]))
        code |= 8u;
    if (lt_s(proj[2], proj[1]))
        code |= 4u;
    const uint32_t maxIdx = (0x00321312u >> code) & 3u;
    const uint32_t minIdx = (0x21312300u >> code) & 3u;
    const uint32_t midIdx = (0x12300321u >> code) & 3u;
    g.st32(sp + 0x18u, maxIdx);
    g.st32(sp + 0x14u, midIdx);
    g.st32(sp + 0x10u, minIdx);

    if (lt_s(g.ldf(gp - 0x7D74u), facing) || lt_s(facing, g.ldf(gp - 0x7D70u)))
    {
        // The whole face.
        copy12(g, out, tri + 0x30u);
        g.st32(out + 0x50u, out + 0x10u);
        // The winding is reversed when exactly one of "flip" and "facing away" holds (the game only tests
        // flip == 0 after negating the normal; otherwise it branches on flip itself).
        const bool away = lt_s(facing, 0.0f);
        const bool reversed = away ? flip != 0 : flip == 0;
        if (away)
        {
            const float x = neg_s(g.ldf(out)), y = neg_s(g.ldf(out + 4u)), z = neg_s(g.ldf(out + 8u));
            g.stf(out, x);
            g.stf(out + 4u, y);
            g.stf(out + 8u, z);
        }
        const uint32_t order[2][3] = {{0u, 4u, 8u}, {0u, 8u, 4u}};
        const uint32_t *o = order[reversed ? 1 : 0];
        for (uint32_t i = 0; i < 3u; ++i)
            copy12(g, g.ld32(out + 0x50u) + i * 0x10u, g.ld32(sp + o[i]));
        g.st16(out + 0x56u, 0);
        g.st16(out + 0x54u, 3);
    }
    else
    {
        const uint32_t a = g.ld32(sp + minIdx * 4u), b = g.ld32(sp + midIdx * 4u);
        g.stf(sp + 0x30u, sub_s(g.ldf(a), g.ldf(b)));
        g.stf(sp + 0x34u, sub_s(g.ldf(a + 4u), g.ldf(b + 4u)));
        g.stf(sp + 0x38u, sub_s(g.ldf(a + 8u), g.ldf(b + 8u)));
        setReg(ctx, 4, sp + 0x30u);
        setReg(ctx, 5, sp + 0x30u);
        setReg(ctx, 6, code);
        setReg64(ctx, 8, triReg);
        call(rdram, ctx, runtime, 0x2B4830u);
        const float ex = g.ldf(sp + 0x30u), ey = g.ldf(sp + 0x34u), ez = g.ldf(sp + 0x38u);
        float along = add_s(add_s(mul_s(g.ldf(dir), ex), mul_s(g.ldf(dir + 4u), ey)), mul_s(g.ldf(dir + 8u), ez));
        if (lt_s(along, 0.5f))
        {
            // The edge: dir with its part along the edge taken out.
            g.st32(out + 0x50u, out + 0x10u);
            const uint32_t pMin = g.ld32(sp + g.ld32(sp + 0x10u) * 4u);
            const uint32_t pMid = g.ld32(sp + g.ld32(sp + 0x14u) * 4u);
            const uint32_t minZ = g.ld32(pMin + 8u);
            copy12(g, out + 0x10u, pMin);
            const uint32_t midZ = g.ld32(pMid + 8u);
            copy12(g, g.ld32(out + 0x50u) + 0x10u, pMid);
            g.st16(out + 0x54u, 2);
            along = neg_s(along);
            const float ox = add_s(g.ldf(dir), mul_s(g.ldf(sp + 0x30u), along));
            const float ey2 = mul_s(g.ldf(sp + 0x34u), along), ez2 = mul_s(g.ldf(sp + 0x38u), along);
            g.stf(out, ox);
            g.stf(out + 4u, add_s(g.ldf(dir + 4u), ey2));
            g.stf(out + 8u, add_s(g.ldf(dir + 8u), ez2));
            setReg64(ctx, 4, outReg);
            setReg64(ctx, 5, outReg);
            setReg(ctx, 6, 2);
            setReg(ctx, 7, midZ);
            setReg(ctx, 8, minZ);
            call(rdram, ctx, runtime, 0x2B4830u);
            g.st16(out + 0x56u, g.ld16(0x6AEC80u + g.ld32(sp + 0x18u) * 2u));
        }
        else
        {
            // Only the smallest point.
            g.st32(out + 0x50u, out + 0x10u);
            const uint32_t idx = g.ld32(sp + 0x10u);
            const uint32_t pMin = g.ld32(sp + idx * 4u);
            copy12(g, out + 0x10u, pMin);
            const uint16_t tag = g.ld16(0x6AEC80u + (idx + 3u) * 2u);
            g.st16(out + 0x54u, 1);
            copy12(g, out, dir);
            g.st16(out + 0x56u, tag);
        }
    }
    ctx->f[0] = neg_s(g.ldf(sp + 0x20u + g.ld32(sp + 0x10u) * 4u));
    g.stf(out + 0xCu, ctx->f[0]);
    setReg64(ctx, 2, outReg);
    saved[0] = g.ld64(sp + 0x60u);
    saved[1] = g.ld64(sp + 0x68u);
    saved[2] = g.ld64(sp + 0x50u);
    saved[3] = g.ld64(sp + 0x58u);
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp + 0x40u));
    retVoid(ctx);
}
} // namespace fn_002d3460

// ===== 0x2D38F0 TransformTriangleEdges (was 002d38f0_TransformTriangleEdges.cpp) =====
// 0x2D38F0 TransformTriangleEdges(points, matrix, out, edges): points is three points (+0, +0x10, +0x20) and a
// fourth one at +0x30, with a size at +0x1C. When matrix is 0 or points itself the points are used as they are;
// otherwise each is rotated by matrix (rows +0 / +0x10 / +0x20) into the frame at +0x40.. and the first three are
// also moved by its position (+0x30) into the frame at +0.. (the fourth is only rotated, at +0x30).
// out gets the fourth point (12 bytes) and the size twice (+0xC, +0x10). edges gets p1 - p0, p2 - p0 and
// p2 - p1, each normalized in place by 0x2B4830. Returns 1.
// 0x90-byte frame: the points +0..+0x3B, the rotated ones +0x40..+0x6B, ra +0x70, s0 +0x80.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002d38f0 {
PS2X_DECOMP(0x2D38F0, TransformTriangleEdges, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t points = reg(ctx, 4);
    uint32_t matrix = reg(ctx, 5);
    const uint32_t out = reg(ctx, 6);
    const uint64_t edgesReg = reg64(ctx, 7);
    const uint32_t edges = static_cast<uint32_t>(edgesReg);
    Frame f(ctx, 0x90);
    const uint32_t sp = f.at(0);
    uint64_t saved[2]; // s0
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    g.st64(sp + 0x80u, saved[0]);
    g.st64(sp + 0x88u, saved[1]);
    g.st64(sp + 0x70u, reg64(ctx, 31));
    setReg64(ctx, 16, edgesReg);

    if (matrix == points || matrix == 0)
    {
        matrix = points;
    }
    else
    {
        for (uint32_t row = 0; row < 4u; ++row)
        {
            const float x = g.ldf(points + row * 0x10u), y = g.ldf(points + row * 0x10u + 4u);
            const float z = g.ldf(points + row * 0x10u + 8u);
            float v[3];
            for (uint32_t k = 0; k < 3u; ++k)
                v[k] = add_s(add_s(mul_s(x, g.ldf(matrix + k * 4u)), mul_s(y, g.ldf(matrix + 0x10u + k * 4u))),
                             mul_s(z, g.ldf(matrix + 0x20u + k * 4u)));
            if (row < 3u)
            {
                for (uint32_t k = 0; k < 3u; ++k)
                    g.stf(sp + 0x40u + row * 0x10u + k * 4u, v[k]);
                for (uint32_t k = 0; k < 3u; ++k)
                    g.stf(sp + row * 0x10u + k * 4u, add_s(v[k], g.ldf(matrix + 0x30u + k * 4u)));
            }
            else
            {
                for (uint32_t k = 0; k < 3u; ++k)
                    g.stf(sp + 0x30u + k * 4u, v[k]);
            }
        }
        matrix = sp;
    }

    // out: the fourth point, then the size twice.
    const uint64_t xy = g.ld64(matrix + 0x30u);
    const uint32_t z = g.ld32(matrix + 0x38u);
    g.st64(out, xy);
    g.st32(out + 8u, z);
    const uint32_t size = g.ld32(points + 0x1Cu);
    g.st32(out + 0xCu, size);
    g.st32(out + 0x10u, size);

    // edges: p1 - p0, p2 - p0, p2 - p1.
    const uint32_t pairs[3][2] = {{0x10u, 0u}, {0x20u, 0u}, {0x20u, 0x10u}};
    for (uint32_t e = 0; e < 3u; ++e)
        for (uint32_t k = 0; k < 3u; ++k)
            g.stf(edges + e * 0xCu + k * 4u,
                  sub_s(g.ldf(matrix + pairs[e][0] + k * 4u), g.ldf(matrix + pairs[e][1] + k * 4u)));
    for (uint32_t e = 0; e < 3u; ++e)
    {
        setReg(ctx, 4, edges + e * 0xCu);
        setReg(ctx, 5, edges + e * 0xCu);
        call(rdram, ctx, runtime, 0x2B4830u);
    }
    saved[0] = g.ld64(sp + 0x80u);
    saved[1] = g.ld64(sp + 0x88u);
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp + 0x70u));
    ret(ctx, 1);
}
} // namespace fn_002d38f0

// ===== 0x2D3C50 SweepToSegment2D3C50 (was 002d3c50_SweepToSegment2D3C50.cpp) =====
// 0x2D3C50 SweepToSegment2D3C50 (closest, from, delta, start, end; f12 radius): sweeps a sphere of the radius from `from` along `delta` against the
// segment start-end. 0x2AA350 tests it against the infinite line through start along the normalised direction
// (0x2B4830); a hit (answer > 0) at fraction t = num / den (its two out floats) gives the hit point from + delta * t,
// whose projection onto the segment is clamped: before start it hands start, past the end end, to 0x2AA9B8 (the sweep
// against that end point, 2.0 when it misses, else its own num / den); inside, the projected point goes to `closest` and
// t is returned. Returns 2.0 in f0 for a miss, the last test's answer in v0
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002d3c50 {
PS2X_DECOMP(0x2D3C50, SweepToSegment2D3C50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t closest = arg(ctx, 0), from = arg(ctx, 1), delta = arg(ctx, 2), start = arg(ctx, 3), end = arg(ctx, 4);
    float *const f = ctx->f;
    const float radius = f[12];
    const Frame frame(ctx, 0xC0);
    const uint32_t frac = frame.at(0), dir = frame.at(0x10), hit = frame.at(0x20), rel = frame.at(0x30);
    const float dx = sub_s(g.ldf(end + 0), g.ldf(start + 0)), dy = sub_s(g.ldf(end + 4), g.ldf(start + 4)), dz = sub_s(g.ldf(end + 8), g.ldf(start + 8));
    g.stf(dir + 0, dx);
    g.stf(dir + 4, dy);
    g.stf(dir + 8, dz);
    const float lengthSq = add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), mul_s(dz, dz));
    jal(rdram, ctx, runtime, 0x2B4830u, {dir, dir});
    f[12] = radius;
    jal(rdram, ctx, runtime, 0x2AA350u, {frac, from, delta, start, dir, 0, 0});
    if (static_cast<int64_t>(reg64(ctx, 2)) <= 0)
    {
        f[0] = 2.0f;
        retVoid(ctx);
        return;
    }
    const float t = div_s(g.ldf(frac + 0), g.ldf(frac + 4));
    const float hx = add_s(g.ldf(from + 0), mul_s(g.ldf(delta + 0), t));
    const float hy = add_s(g.ldf(from + 4), mul_s(g.ldf(delta + 4), t));
    const float hz = add_s(g.ldf(from + 8), mul_s(g.ldf(delta + 8), t));
    g.stf(hit + 0, hx);
    g.stf(hit + 4, hy);
    g.stf(hit + 8, hz);
    const float sx = g.ldf(start + 0);
    const float rx = sub_s(hx, sx), ry = sub_s(hy, g.ldf(start + 4)), rz = sub_s(hz, g.ldf(start + 8));
    g.stf(rel + 0, rx);
    g.stf(rel + 4, ry);
    g.stf(rel + 8, rz);
    const float ux = g.ldf(dir + 0), uy = g.ldf(dir + 4), uz = g.ldf(dir + 8);
    const float along = add_s(add_s(mul_s(rx, ux), mul_s(ry, uy)), mul_s(rz, uz));
    uint32_t point;
    if (lt_s(along, 0.0f))
        point = start;
    else if (lt_s(lengthSq, mul_s(along, along)))
        point = end;
    else
    {
        g.stf(closest + 0, add_s(sx, mul_s(ux, along)));
        g.stf(closest + 4, add_s(g.ldf(start + 4), mul_s(uy, along)));
        g.stf(closest + 8, add_s(g.ldf(start + 8), mul_s(uz, along)));
        f[0] = t;
        retVoid(ctx); // v0 is 0x2AA350's answer
        return;
    }
    for (uint32_t k = 0; k < 12; ++k)
        g.st8(closest + k, g.ld8(point + k));
    f[12] = radius;
    jal(rdram, ctx, runtime, 0x2AA9B8u, {frac, from, delta, closest});
    if (static_cast<int64_t>(reg64(ctx, 2)) <= 0)
        f[0] = 2.0f;
    else
        f[0] = div_s(g.ldf(frac + 0), g.ldf(frac + 4));
    retVoid(ctx);
}
} // namespace fn_002d3c50

// ===== 0x2D3E88 SameSideOfEdge (was 002d3e88_SameSideOfEdge.cpp) =====
// 0x2D3E88 SameSideOfEdge (p, q, a, b): whether p and q lie on the same side of the edge a-b: the cross products (b - a) x (p - a) and
// (b - a) x (q - a) have a dot product of 0 or more (1, else 0)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002d3e88 {
PS2X_DECOMP(0x2D3E88, SameSideOfEdge, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0), q = arg(ctx, 1), a = arg(ctx, 2), b = arg(ctx, 3);
    const float ax = g.ldf(a), ay = g.ldf(a + 4), az = g.ldf(a + 8);
    const float ex = sub_s(g.ldf(b), ax), ey = sub_s(g.ldf(b + 4), ay), ez = sub_s(g.ldf(b + 8), az);
    const float px = sub_s(g.ldf(p), ax), py = sub_s(g.ldf(p + 4), ay), pz = sub_s(g.ldf(p + 8), az);
    const float c1x = sub_s(mul_s(ey, pz), mul_s(ez, py));
    const float c1y = sub_s(mul_s(ez, px), mul_s(ex, pz));
    const float c1z = sub_s(mul_s(ex, py), mul_s(ey, px));
    const float qx = sub_s(g.ldf(q), ax), qy = sub_s(g.ldf(q + 4), ay), qz = sub_s(g.ldf(q + 8), az);
    const float c2x = sub_s(mul_s(ey, qz), mul_s(ez, qy));
    const float c2y = sub_s(mul_s(ez, qx), mul_s(ex, qz));
    const float c2z = sub_s(mul_s(ex, qy), mul_s(ey, qx));
    const float dot = add_s(add_s(mul_s(c1x, c2x), mul_s(c1y, c2y)), mul_s(c1z, c2z));
    ctx->f[0] = c2y;
    ret(ctx, le_s(0.0f, dot) ? 1 : 0);
}
} // namespace fn_002d3e88

// ===== 0x2D3F90 SweepTriangle (was 002d3f90_SweepTriangle.cpp) =====
// 0x2D3F90 SweepTriangle(tri, from, to, hit): sweeps a sphere of radius tri+0x4C from from to to against the
// triangle tri (points +0 / +0x10 / +0x20, in its own space with the face at z = 0). Returns 1 on a hit and
// fills hit: +0 tri, +4 the contact position, +0x10 the push-out normal, +0x1C the distance travelled.
// - Both ends beyond the radius on the same side: 0.
// - The start beyond the radius: the point where the path meets the plane z = +-radius; when it is inside all
//   three edges (0x2D3E88(p, t0, t1, t2), (p, t1, t0, t2), (p, t2, t0, t1)) that is the hit, with the normal
//   (0, 0, +-1) and the distance t * |to - from|.
// - The start within the radius and inside all three edges: a hit at from, distance 0, the normal -dir
//   normalized (0x2B4830).
// - Otherwise each edge is tested by 0x2D3C50(contact, from, dir, a, b, radius) (frame +0x50 / +0x5C / +0x68,
//   fractions +0x80..+0x88); the smallest fraction is picked as in 0x2D3020 (the indices go to +0x90..+0x98).
//   Above 1: 0. Exactly 0: a hit at from with the normal -dir. Else the hit is from + dir * t, the distance
//   t * |dir| and the normal (hit - contact) normalized.
// 0x110-byte frame: from +0, to +0x10, the plane point +0x20, dir +0x30, the normal +0x40, ra +0xA0,
// s4..s0 +0xB0..+0xF0, f20 +0x100, f21 +0x108.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE, as PS2Recomp's FPU macros do; the
// real EE FPU rounds toward zero (chops) and has no NaN/Inf/denormals (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002d3f90 {
namespace
{
void copy12(const ps2x_decomp::Guest &g, uint32_t to, uint32_t from)
{
    const uint64_t xy = g.ld64(from);
    const uint32_t z = g.ld32(from + 8u);
    g.st64(to, xy);
    g.st32(to + 8u, z);
}
}

PS2X_DECOMP(0x2D3F90, SweepTriangle, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t triReg = reg64(ctx, 4);
    const uint32_t tri = static_cast<uint32_t>(triReg);
    const uint32_t fromArg = reg(ctx, 5), toArg = reg(ctx, 6);
    const uint64_t hitReg = reg64(ctx, 7);
    const uint32_t hit = static_cast<uint32_t>(hitReg);
    Frame f(ctx, 0x110);
    const uint32_t sp = f.at(0);
    uint64_t saved[10]; // s0-s4
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[5] = {0xF0u, 0xE0u, 0xD0u, 0xC0u, 0xB0u}; // s0..s4
    for (int i = 0; i < 5; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0xA0u, reg64(ctx, 31));
    g.stf(sp + 0x108u, ctx->f[21]);
    g.stf(sp + 0x100u, ctx->f[20]);
    setReg64(ctx, 17, triReg);
    setReg64(ctx, 20, hitReg);
    const uint32_t p0 = tri, p1 = tri + 0x10u, p2 = tri + 0x20u;

    copy12(g, sp, fromArg);
    copy12(g, sp + 0x10u, toArg);
    const float radius = g.ldf(tri + 0x4Cu);
    ctx->f[21] = radius;
    bool done = false;
    uint64_t result = 0;
    {
        const float fz = g.ldf(sp + 8u), tz = g.ldf(sp + 0x18u);
        if (lt_s(radius, abs_s(fz)) && lt_s(radius, abs_s(tz)) && lt_s(0.0f, mul_s(fz, tz)))
        {
            // Both ends beyond the radius on the same side.
            ctx->f[0] = 0.0f;
            done = true;
        }
    }
    setReg(ctx, 16, p1);
    setReg(ctx, 18, p2);

    const auto edgeTest = [&](uint32_t p) {
        const uint32_t sets[3][3] = {{p0, p1, p2}, {p1, p0, p2}, {p2, p0, p1}};
        for (const auto &s : sets)
        {
            setReg(ctx, 4, p);
            setReg(ctx, 5, s[0]);
            setReg(ctx, 6, s[1]);
            setReg(ctx, 7, s[2]);
            call(rdram, ctx, runtime, 0x2D3E88u);
            if (reg64(ctx, 2) == 0)
                return false;
        }
        return true;
    };
    const auto pushBack = [&](float distance) {
        // The normal is -dir normalized; the hit is at from.
        setReg(ctx, 4, sp + 0x40u);
        setReg(ctx, 5, sp + 0x30u);
        call(rdram, ctx, runtime, 0x2B4830u);
        const float x = neg_s(g.ldf(sp + 0x40u)), y = neg_s(g.ldf(sp + 0x44u)), z = neg_s(g.ldf(sp + 0x48u));
        g.stf(sp + 0x40u, x);
        g.stf(sp + 0x44u, y);
        g.stf(sp + 0x48u, z);
        ctx->f[0] = z;
        g.stf(hit + 0x1Cu, distance);
        copy12(g, hit + 4u, sp);
    };

    if (!done)
    {
        const float fx = g.ldf(sp), fy = g.ldf(sp + 4u), fz = g.ldf(sp + 8u);
        const float dx = sub_s(g.ldf(sp + 0x10u), fx), dy = sub_s(g.ldf(sp + 0x14u), fy);
        const float dz = sub_s(g.ldf(sp + 0x18u), fz);
        g.stf(sp + 0x30u, dx);
        g.stf(sp + 0x34u, dy);
        g.stf(sp + 0x38u, dz);
        g.st32(hit, tri);
        bool faceHit = false;
        if (lt_s(radius, abs_s(fz)))
        {
            // The start is beyond the radius: where the path meets the plane z = +-radius.
            const float side = lt_s(fz, 0.0f) ? neg_s(radius) : radius;
            const float t = div_s(sub_s(side, fz), dz);
            ctx->f[20] = t;
            g.stf(sp + 0x20u, add_s(fx, mul_s(dx, t)));
            g.stf(sp + 0x24u, add_s(fy, mul_s(dy, t)));
            g.stf(sp + 0x28u, add_s(fz, mul_s(dz, t)));
            if (edgeTest(sp + 0x20u))
            {
                g.st32(sp + 0x40u, 0);
                const float nz = lt_s(g.ldf(sp + 8u), g.ldf(sp + 0x40u)) ? -1.0f : 1.0f;
                g.st32(sp + 0x44u, 0);
                const float ex = g.ldf(sp + 0x30u), ey = g.ldf(sp + 0x34u), ez = g.ldf(sp + 0x38u);
                g.stf(sp + 0x48u, nz);
                const float length = sqrt_s(add_s(add_s(mul_s(ex, ex), mul_s(ey, ey)), mul_s(ez, ez)));
                ctx->f[0] = mul_s(ctx->f[20], length);
                g.stf(hit + 0x1Cu, ctx->f[0]);
                copy12(g, hit + 4u, sp + 0x20u);
                faceHit = true;
            }
        }
        else if (edgeTest(sp))
        {
            pushBack(0.0f);
            faceHit = true;
        }

        if (faceHit)
        {
            result = 1;
        }
        else
        {
            // The edges.
            const uint32_t dir = sp + 0x30u;
            setReg(ctx, 19, dir);
            const uint32_t edges[3][2] = {{p0, p1}, {p1, p2}, {p2, p0}};
            for (uint32_t e = 0; e < 3u; ++e)
            {
                setReg(ctx, 4, sp + 0x50u + e * 0xCu);
                setReg(ctx, 5, sp);
                setReg(ctx, 6, dir);
                setReg(ctx, 7, edges[e][0]);
                setReg(ctx, 8, edges[e][1]);
                ctx->f[12] = ctx->f[21];
                call(rdram, ctx, runtime, 0x2D3C50u);
                g.stf(sp + 0x80u + e * 4u, ctx->f[0]);
            }
            const float a = g.ldf(sp + 0x80u), b = g.ldf(sp + 0x84u), c = ctx->f[0];
            uint32_t code = lt_s(b, a) ? 0x10u : 0u;
            if (lt_s(c, a))
                code |= 8u;
            if (lt_s(c, b))
                code |= 4u;
            const uint32_t minIdx = (0x21312300u >> code) & 3u;
            const uint32_t maxIdx = (0x00321312u >> code) & 3u;
            const uint32_t midIdx = (0x12300321u >> code) & 3u;
            ctx->f[0] = 1.0f;
            const float t = g.ldf(sp + 0x80u + minIdx * 4u);
            g.st32(sp + 0x98u, maxIdx);
            g.st32(sp + 0x94u, midIdx);
            g.st32(sp + 0x90u, minIdx);
            if (le_s(t, 1.0f))
            {
                result = 1;
                ctx->f[20] = 0.0f;
                setReg(ctx, 6, code);
                setReg(ctx, 7, minIdx);
                if (eq_s(t, 0.0f))
                {
                    pushBack(ctx->f[20]);
                }
                else
                {
                    const float ex = g.ldf(sp + 0x30u), ey = g.ldf(sp + 0x34u), ez = g.ldf(sp + 0x38u);
                    const float length = sqrt_s(add_s(add_s(mul_s(ex, ex), mul_s(ey, ey)), mul_s(ez, ez)));
                    g.stf(hit + 0x1Cu, mul_s(t, length));
                    const float mx = mul_s(ex, t), mz = mul_s(ez, t);
                    const float hx0 = g.ldf(sp);
                    const float my = mul_s(ey, t);
                    const float hx = add_s(hx0, mx), hy = add_s(g.ldf(sp + 4u), my), hz = add_s(g.ldf(sp + 8u), mz);
                    g.stf(hit + 4u, hx);
                    g.stf(hit + 8u, hy);
                    g.stf(hit + 0xCu, hz);
                    const uint32_t contact = sp + 0x50u + minIdx * 0xCu;
                    g.stf(sp + 0x40u, sub_s(hx, g.ldf(contact)));
                    g.stf(sp + 0x44u, sub_s(hy, g.ldf(contact + 4u)));
                    g.stf(sp + 0x48u, sub_s(hz, g.ldf(contact + 8u)));
                    setReg(ctx, 4, sp + 0x40u);
                    setReg(ctx, 5, sp + 0x40u);
                    call(rdram, ctx, runtime, 0x2B4830u);
                }
            }
        }
        if (result != 0)
            copy12(g, hit + 0x10u, sp + 0x40u);
    }
    setReg64(ctx, 2, result);
    for (int i = 0; i < 5; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp + 0xA0u));
    ctx->f[21] = g.ldf(sp + 0x108u);
    ctx->f[20] = g.ldf(sp + 0x100u);
    retVoid(ctx);
}
} // namespace fn_002d3f90

// ===== 0x2D4498 ReturnTrue2D4498 (was 002d4498_ReturnTrue2D4498.cpp) =====
// 0x2D4498 ReturnTrue2D4498 (): an empty handler: returns 1
#include "decomp_d.h"
namespace fn_002d4498 {
PS2X_DECOMP(0x2D4498, ReturnTrue2D4498, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 1);
}
} // namespace fn_002d4498

// ===== 0x2D44A8 GetMember30 (was 002d44a8_GetMember30.cpp) =====
// 0x2D44A8 GetMember30 (obj): returns &obj->+0x30 (an embedded member)
#include "decomp_d.h"
namespace fn_002d44a8 {
PS2X_DECOMP(0x2D44A8, GetMember30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, arg(ctx, 0) + 0x30);
}
} // namespace fn_002d44a8

// ===== 0x2D44B0 GetEffectSwingTerms (was 002d44b0_GetEffectSwingTerms.cpp) =====
// 0x2D44B0 GetEffectSwingTerms (fx, a, b): 0x2D2EA0(fx, &v) (a vec4 in a 0x50-byte frame); b = v.xyz; with w = v.w and K at gp-0x7D6C:
// a = {w*w*K, the same, the same, 0, 0, 0, 1}; returns 2 * fx->+0x4C * w * w
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002d44b0 {
PS2X_DECOMP(0x2D44B0, GetEffectSwingTerms, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fx = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2);
    Frame frame(ctx, 0x50);
    const uint32_t v = frame.at(0);
    setReg(ctx, 5, v);
    jal(rdram, ctx, runtime, 0x2D2EA0u);
    const float w = g.ldf(v + 0xC);
    const float k = g.ldf(0x6BB070u - 0x7D6Cu);
    const uint64_t xy = g.ldu64(v);
    const uint32_t z = g.ld32(v + 8);
    g.stu64(b, xy);
    g.st32(b + 8, z);
    const float x = mul_s(w, mul_s(w, k));
    g.st32(a + 0xC, 0);
    g.st32(a + 0x10, 0);
    g.stf(a + 0x18, 1.0f);
    g.st32(a + 0x14, 0);
    g.stf(a + 0, x);
    g.stf(a + 8, x);
    g.stf(a + 4, x);
    const float r = g.ldf(fx + 0x4C);
    ctx->f[0] = mul_s(mul_s(add_s(r, r), w), w);
    setReg64(ctx, 2, xy);
    retVoid(ctx);
}
} // namespace fn_002d44b0

// ===== 0x2D4550 PickBoxCorner (was 002d4550_PickBoxCorner.cpp) =====
// 0x2D4550 PickBoxCorner (m, dir, out): the negated dot products of dir with the three rows of m pick one of m's first four 16-byte rows
// (by which is smallest: index (0x21312300 >> code) & 3), copied to out (12 bytes); returns out
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002d4550 {
PS2X_DECOMP(0x2D4550, PickBoxCorner, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0), dir = arg(ctx, 1), out = arg(ctx, 2);
    const float d0 = g.ldf(dir), d1 = g.ldf(dir + 4), d2 = g.ldf(dir + 8);
    const float x = neg_s(add_s(add_s(mul_s(d0, g.ldf(m + 0)), mul_s(d1, g.ldf(m + 4))), mul_s(d2, g.ldf(m + 8))));
    const float y = neg_s(add_s(add_s(mul_s(d0, g.ldf(m + 0x10)), mul_s(d1, g.ldf(m + 0x14))), mul_s(d2, g.ldf(m + 0x18))));
    const float z = neg_s(add_s(add_s(mul_s(d0, g.ldf(m + 0x20)), mul_s(d1, g.ldf(m + 0x24))), mul_s(d2, g.ldf(m + 0x28))));
    const uint32_t tmp = reg(ctx, 29) - 0x10; // the game keeps {x, y, z} in its stack frame
    g.stf(tmp, x);
    g.stf(tmp + 4, y);
    g.stf(tmp + 8, z);
    uint32_t code = 0;
    if (lt_s(y, x))
        code = 0x10;
    if (lt_s(z, x))
        code |= 8;
    if (lt_s(z, y))
        code |= 4;
    const uint32_t row = m + ((0x21312300u >> code) & 3) * 16;
    g.stf(out, g.ldf(row));
    g.stf(out + 4, g.ldf(row + 4));
    ctx->f[0] = g.ldf(row + 8);
    g.stf(out + 8, ctx->f[0]);
    setReg64(ctx, 2, reg64(ctx, 6));
    retVoid(ctx);
}
} // namespace fn_002d4550

// ===== 0x2D4648 GetBoxExtentAlong (was 002d4648_GetBoxExtentAlong.cpp) =====
// 0x2D4648 GetBoxExtentAlong (m, dir, &max, &min): the dot products of dir with m's three rows; the largest goes to max and the smallest
// to min (picked by the comparison code, as in PickBoxCorner); returns 1
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002d4648 {
PS2X_DECOMP(0x2D4648, GetBoxExtentAlong, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0), dir = arg(ctx, 1), maxOut = arg(ctx, 2), minOut = arg(ctx, 3);
    const float d0 = g.ldf(dir), d1 = g.ldf(dir + 4), d2 = g.ldf(dir + 8);
    float v[3];
    v[0] = add_s(add_s(mul_s(d0, g.ldf(m + 0)), mul_s(d1, g.ldf(m + 4))), mul_s(d2, g.ldf(m + 8)));
    v[1] = add_s(add_s(mul_s(d0, g.ldf(m + 0x10)), mul_s(d1, g.ldf(m + 0x14))), mul_s(d2, g.ldf(m + 0x18)));
    v[2] = add_s(add_s(mul_s(d0, g.ldf(m + 0x20)), mul_s(d1, g.ldf(m + 0x24))), mul_s(d2, g.ldf(m + 0x28)));
    uint32_t code = 0;
    if (lt_s(v[1], v[0]))
        code = 0x10;
    if (lt_s(v[2], v[0]))
        code |= 8;
    if (lt_s(v[2], v[1]))
        code |= 4;
    const uint32_t hi = (0x21312300u >> code) & 3, lo = (0x00321312u >> code) & 3;
    g.stf(maxOut, v[hi]);
    ctx->f[0] = v[lo];
    g.stf(minOut, ctx->f[0]);
    ret(ctx, 1);
}
} // namespace fn_002d4648

// ===== 0x2D4768 ReturnZeroFloat2D4768 (was 002d4768_ReturnZeroFloat2D4768.cpp) =====
// 0x2D4768 ReturnZeroFloat2D4768 (): an empty float handler: f0 = 0.0, v0 untouched
#include "decomp_d.h"
namespace fn_002d4768 {
PS2X_DECOMP(0x2D4768, ReturnZeroFloat2D4768, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ctx->f[0] = 0.0f;
    retVoid(ctx);
}
} // namespace fn_002d4768

// ===== 0x2D4778 LoadVu0CollisionData (was 002d4778_LoadVu0CollisionData.cpp) =====
// 0x2D4778 LoadVu0CollisionData(self): starts 0x2D56F0(0x3372F0) and, when that gives something, fills VU0 data
// memory (0x11004000; the test kit cannot see it, so only f0, v0 and the call were compared): the 0x1000-byte table at 0x683038 copied in, the tolerance (the float at
// *(*(self +0x70)) + 0xC014) at +8, then the quadword addresses (VU0 byte offset / 8) of the work areas the micro
// program uses, at +0x710..+0x850 (and 0 at +0x790). Returns what 0x2D56F0 returned (0 = nothing done).
// 0xA0-byte frame: ra +0, fp +0x10, s7 +0x20, s6 +0x30, s5..s0 +0x40..+0x90.
#include "ps2x_decomp.h"
namespace fn_002d4778 {
PS2X_DECOMP(0x2D4778, LoadVu0CollisionData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = reg(ctx, 4);
    Frame f(ctx, 0xA0);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[8] = {0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x10u, saved[16]);
    g.st64(sp + 0x18u, saved[17]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    const auto finish = [&](uint32_t result) {
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg(ctx, 2, result);
        retVoid(ctx);
    };
    const uint32_t world = g.ld32(self + 0x70u);
    setReg(ctx, 4, 0x3372F0u);
    call(rdram, ctx, runtime, 0x2D56F0u);
    const uint32_t started = reg(ctx, 2);
    if (started == 0)
        return finish(0);
    constexpr uint32_t kVu0 = 0x11004000u;
    for (uint32_t i = 0; i < 0x1000u; i += 8u)
        g.st64(kVu0 + i, g.ld64(0x683038u + i));
    const uint32_t tolerance = g.ld32(g.ld32(g.ld32(world)) + 0xC014u);
    g.st32(kVu0 + 8u, tolerance);
    std::memcpy(&ctx->f[0], &tolerance, 4); // (lwc1 / swc1 through f0)
    // (VU0 address, work area byte offset) pairs, stored in the game's order
    static const uint32_t areas[][2] = {
        {0x710, 0x000}, {0x720, 0x030}, {0x730, 0x048}, {0x740, 0x070}, {0x750, 0x158}, {0x7A0, 0x250},
        {0x7B0, 0x270}, {0x7C0, 0x2C0}, {0x7D0, 0x300}, {0x610, 0xC80}, {0x620, 0xD10}, {0x630, 0xD20},
        {0x640, 0xD50}, {0x650, 0xD80}, {0x810, 0x830}, {0x820, 0x840}, {0x830, 0x858}, {0x840, 0x918},
        {0x850, 0xAD0},
    };
    for (const auto &a : areas)
        g.st32(kVu0 + a[0], a[1] >> 3);
    g.st32(kVu0 + 0x790u, 0);
    finish(started);
}
} // namespace fn_002d4778

// ===== 0x2D4A70 ShapeBoxVU0_2D4A70 (was 002d4a70_ShapeBoxVU0_2D4A70.cpp) =====
// 0x2D4A70 ShapeBoxVU0_2D4A70(shape, matrix, -, out): when the shape's kind (u16 at *(shape+0x5C)) is set, passes
// it to VU0 (vi2) and runs the VU0 microprogram 0xDD0 on the matrix (vf3-vf6) and an offset vf7: for kind 4 the
// matrix is the shape's own (+0) and vf7 = 0, otherwise the matrix argument and vf7 = shape+0x40. The result
// (vf2, vf1) is stored at out / out+0x10; returns out, or 0 when the kind is 0.
// PS2RECOMP-QUIRK: the vcallms runs the VU0 microprogram through the runtime (executeVU0Microprogram), as
// PS2Recomp's code does; on the PS2 the VU0 runs it in parallel with the EE (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002d4a70 {
PS2X_DECOMP(0x2D4A70, ShapeBoxVU0_2D4A70, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto lqc2 = [&](int v, uint32_t a) { // 128-bit load into VU0 vf (the low four address bits ignored)
        a &= ~0xFu;
        const uint64_t w[2] = {g.ld64(a), g.ld64(a + 8u)};
        std::memcpy(&ctx->vu0_vf[v], w, 16);
    };
    const auto sqc2 = [&](int v, uint32_t a) {
        a &= ~0xFu;
        uint64_t w[2];
        std::memcpy(w, &ctx->vu0_vf[v], 16);
        g.st64(a, w[0]);
        g.st64(a + 8u, w[1]);
    };
    const auto vcallms = [&](uint32_t address) { // PS2RECOMP-QUIRK: see the note at the top
        ctx->vu0_tpc = address;
        runtime->executeVU0Microprogram(rdram, ctx, address);
    };
    const uint32_t shape = arg(ctx, 0), out = arg(ctx, 3);
    setReg64(ctx, 6, reg64(ctx, 4));
    const uint32_t kind = g.ld16(g.ld32(shape + 0x5Cu));
    setReg(ctx, 2, kind);
    if (kind == 0)
        return ret(ctx, 0u);
    ctx->vi[2] = static_cast<uint16_t>(kind); // ctc2 v0, vi2
    const uint32_t kind2 = g.ld16(g.ld32(shape + 0x5Cu));
    setReg(ctx, 3, kind2);
    setReg(ctx, 4, 4u);
    if (kind2 == 4u)
    {
        setReg64(ctx, 5, reg64(ctx, 6));
        ctx->vu0_vf[7] = _mm_setzero_ps(); // vsub vf7, vf0, vf0
    }
    else
    {
        setReg(ctx, 2, shape + 0x40u);
        lqc2(7, shape + 0x40u);
    }
    const uint32_t m = arg(ctx, 1);
    setReg(ctx, 4, m + 0x10u);
    setReg(ctx, 3, m + 0x20u);
    setReg(ctx, 2, m + 0x30u);
    lqc2(3, m);
    lqc2(4, m + 0x10u);
    lqc2(5, m + 0x20u);
    lqc2(6, m + 0x30u);
    vcallms(0xDD0u);
    sqc2(2, out);
    sqc2(1, out + 0x10u);
    ret(ctx, out);
}
} // namespace fn_002d4a70

// ===== 0x2D4AF0 ShapeBoxInFrameVU0_2D4AF0 (was 002d4af0_ShapeBoxInFrameVU0_2D4AF0.cpp) =====
// 0x2D4AF0 ShapeBoxInFrameVU0_2D4AF0(shape, frame, -, out): as 0x2D4A70, but unless the shape's data (+0x5C) has
// flag 2 at +0x40, the shape has flag 0x20000 (+0xC) or there is no frame, first multiplies the shape's matrix by
// the frame (VU0 microprogram 0xE68: vf1-vf4 x vf5-vf8 -> vf9-vf12) into a local matrix (its +0xC word is first
// set to the two flags words ANDed, then overwritten by the product, as in the game) and uses that. 0x40-byte frame.
// PS2RECOMP-QUIRK: the vcallms runs the VU0 microprogram through the runtime (executeVU0Microprogram), as
// PS2Recomp's code does; on the PS2 the VU0 runs it in parallel with the EE (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002d4af0 {
PS2X_DECOMP(0x2D4AF0, ShapeBoxInFrameVU0_2D4AF0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto lqc2 = [&](int v, uint32_t a) { // 128-bit load into VU0 vf (the low four address bits ignored)
        a &= ~0xFu;
        const uint64_t w[2] = {g.ld64(a), g.ld64(a + 8u)};
        std::memcpy(&ctx->vu0_vf[v], w, 16);
    };
    const auto sqc2 = [&](int v, uint32_t a) {
        a &= ~0xFu;
        uint64_t w[2];
        std::memcpy(w, &ctx->vu0_vf[v], 16);
        g.st64(a, w[0]);
        g.st64(a + 8u, w[1]);
    };
    const auto vcallms = [&](uint32_t address) { // PS2RECOMP-QUIRK: see the note at the top
        ctx->vu0_tpc = address;
        runtime->executeVU0Microprogram(rdram, ctx, address);
    };
    Frame f(ctx, 0x40);
    const uint32_t sp = f.at(0);
    const uint32_t shape = arg(ctx, 0), out = arg(ctx, 3);
    const uint32_t data = g.ld32(shape + 0x5Cu);
    setReg(ctx, 3, data);
    const uint32_t flag2 = g.ld32(data + 0x40u) & 2u;
    setReg(ctx, 2, flag2);
    if (flag2 == 0)
    {
        const uint32_t flag = g.ld32(shape + 0xCu) & 0x20000u;
        setReg(ctx, 3, 0x20000u);
        setReg(ctx, 2, flag);
        if (flag == 0)
        {
            if (reg64(ctx, 5) == 0)
                setReg64(ctx, 5, reg64(ctx, 4));
            else
            {
                const uint32_t frame = arg(ctx, 1);
                for (int k = 0; k < 4; ++k)
                    lqc2(1 + k, shape + k * 0x10u);
                for (int k = 0; k < 4; ++k)
                    lqc2(5 + k, frame + k * 0x10u);
                vcallms(0xE68u);
                const uint64_t t0 = g.ld32(shape + 0xCu), t1 = g.ld32(frame + 0xCu);
                setReg64(ctx, 8, t0);
                setReg64(ctx, 9, t1);
                setReg64(ctx, 10, t0 & t1);
                g.st32(sp + 0xCu, static_cast<uint32_t>(t0 & t1));
                for (int k = 0; k < 4; ++k)
                    sqc2(9 + k, sp + k * 0x10u);
                setReg(ctx, 5, sp);
            }
        }
    }
    const uint32_t data2 = g.ld32(shape + 0x5Cu);
    setReg(ctx, 3, data2);
    const uint32_t kind = g.ld16(data2);
    setReg(ctx, 2, kind);
    if (kind == 0)
        return ret(ctx, 0u);
    ctx->vi[2] = static_cast<uint16_t>(kind); // ctc2 v0, vi2
    const uint32_t kind2 = g.ld16(data2);
    setReg(ctx, 3, kind2);
    setReg(ctx, 2, shape + 0x40u);
    if (kind2 == 4u)
    {
        setReg64(ctx, 5, reg64(ctx, 4));
        ctx->vu0_vf[7] = _mm_setzero_ps(); // vsub vf7, vf0, vf0
    }
    else
        lqc2(7, shape + 0x40u);
    const uint32_t m = arg(ctx, 1);
    setReg(ctx, 4, m + 0x10u);
    setReg(ctx, 3, m + 0x20u);
    setReg(ctx, 2, m + 0x30u);
    lqc2(3, m);
    lqc2(4, m + 0x10u);
    lqc2(5, m + 0x20u);
    lqc2(6, m + 0x30u);
    vcallms(0xDD0u);
    sqc2(2, out);
    sqc2(1, out + 0x10u);
    ret(ctx, out);
}
} // namespace fn_002d4af0

// ===== 0x2D4BE8 CopyPairToScratchpad (was 002d4be8_CopyPairToScratchpad.cpp) =====
// 0x2D4BE8 CopyPairToWorkBlock(pair): when both objects of the pair (+0, +4) have geometry (+8) whose type (+0x5C)
// is 7, copies them into the scratchpad (0x70000000) for the collision code: the two object pointers at +0, then
// for each object its 0x60-byte geometry (the object's +8 now points at the copy), the block the copy's +0x40
// points at (size in its first word; copied by 0x1D7F70(to, block, size), then its six pointers +4..+0x18 moved by
// how far the block moved, and the copy's +0x40 pointed at it; the next free place is rounded up to 16 bytes) and
// the object's 0x40-byte +0x10 record (the object's +0x10 now points at the copy). The first object's parts go
// from +0x10, the second's after them. Returns 0x70000000, or pair when the types differ or something would end
// past 0x70003FFF (what was already copied stays).
// The quadword copies (lq / sq) ignore the low four address bits, as the hardware does; a3 keeps the last
// geometry quadword (+0x50) at the copy calls, as in the game.
// 0x70-byte frame: ra +0, s5..s0 +0x10..+0x60.
#include "ps2x_decomp.h"
#include "ps2x_work_12409.h" // port 12409
namespace fn_002d4be8 {
PS2X_DECOMP(0x2D4BE8, CopyPairToWorkBlock, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pair = reg(ctx, 4);
    Frame f(ctx, 0x70);
    const uint32_t sp = f.at(0);
    uint64_t saved[12]; // s0-s5
    std::memcpy(saved, &ctx->r[16], 12 * sizeof(uint64_t));
    const int slotOf[6] = {0x60, 0x50, 0x40, 0x30, 0x20, 0x10}; // s0..s5
    for (int i = 0; i < 6; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    const auto finish = [&](uint32_t result) {
        std::memcpy(&ctx->r[16], saved, 12 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg(ctx, 2, result);
        retVoid(ctx);
    };
    // port 12409: the collision work block in game memory (was the scratchpad 0x70000000 .. 0x70003FFF)
    const uint32_t kSpr = ps2x_work_12409::setUpCollisionWorkBlock(rdram, ctx, runtime), kSprEnd = kSpr + 0x3FFFu; // PS2-LIMIT-KEPT: same 16 KB, so the same pairs fit as before
    // lq / sq of whole quadwords; the last one read is kept for a3
    uint32_t lastQ[4] = {};
    const auto copyQ = [&](uint32_t to, uint32_t from, uint32_t bytes) {
        for (uint32_t q = 0; q < bytes; q += 16u)
            for (uint32_t w = 0; w < 4; ++w)
            {
                lastQ[w] = g.ld32(((from + q) & ~0xFu) + w * 4u);
                g.st32(((to + q) & ~0xFu) + w * 4u, lastQ[w]);
            }
    };
    // copies the block the geometry copy's +0x40 points at to `to` and moves its six pointers; returns the end
    const auto copyBlock = [&](uint32_t geometry, uint32_t to) {
        setReg(ctx, 4, to);
        call(rdram, ctx, runtime, 0x1D7F70u);
        const uint32_t moved = to - g.ld32(geometry + 0x40u);
        for (uint32_t k = 4; k <= 0x18u; k += 4u)
            g.st32(to + k, g.ld32(to + k) + moved);
        g.st32(geometry + 0x40u, to);
        return moved;
    };
    const auto type = [&](uint32_t object) { return g.ld16(g.ld32(g.ld32(object + 8u) + 0x5Cu)); };
    if (type(g.ld32(pair)) != 7u || type(g.ld32(pair + 4u)) != 7u)
        return finish(pair);
    g.st32(kSpr, g.ld32(pair));
    g.st32(kSpr + 4u, g.ld32(pair + 4u));
    // the first object
    uint32_t geometry = kSpr + 0x10u;
    copyQ(geometry, g.ld32(g.ld32(pair) + 8u), 0x60u);
    g.st32(g.ld32(kSpr) + 8u, geometry);
    uint32_t block = g.ld32(geometry + 0x40u);
    uint32_t to = kSpr + 0x70u;
    uint32_t end = g.ld32(block) + to;
    setReg(ctx, 10, to); // t2
    if (kSprEnd < end)
        return finish(pair);
    setReg(ctx, 5, block);
    setReg(ctx, 6, g.ld32(block));
    std::memcpy(&ctx->r[7], lastQ, 16); // a3
    const uint32_t moved1 = copyBlock(geometry, to);
    uint32_t at = (end + 0xFu) & ~0xFu;
    const uint32_t next = at + 0x40u;
    if (kSprEnd < next)
        return finish(pair);
    copyQ(at, g.ld32(g.ld32(pair) + 0x10u), 0x40u);
    g.st32(g.ld32(kSpr) + 0x10u, at);
    at = (next | 0xFu) & ~0xFu;
    // the second object
    if (kSprEnd < at + 0x60u)
        return finish(pair);
    geometry = at;
    copyQ(geometry, g.ld32(g.ld32(pair + 4u) + 8u), 0x60u);
    g.st32(g.ld32(kSpr + 4u) + 8u, geometry);
    to = at + 0x60u;
    block = g.ld32(geometry + 0x40u);
    end = to + g.ld32(block);
    if (kSprEnd < end)
        return finish(pair);
    setReg(ctx, 5, block);
    setReg(ctx, 6, g.ld32(block));
    std::memcpy(&ctx->r[7], lastQ, 16); // a3
    setReg(ctx, 8, next);   // t0
    setReg(ctx, 9, moved1); // t1
    setReg(ctx, 10, to);    // t2
    copyBlock(geometry, to);
    at = (end + 0xFu) & ~0xFu;
    if (kSprEnd < at + 0x40u)
        return finish(pair);
    copyQ(at, g.ld32(g.ld32(pair + 4u) + 0x10u), 0x40u);
    g.st32(g.ld32(kSpr + 4u) + 0x10u, at);
    finish(kSpr);
}
} // namespace fn_002d4be8

// ===== 0x2D4ED8 RunVU0C08_2D4ED8 (was 002d4ed8_RunVU0C08_2D4ED8.cpp) =====
// 0x2D4ED8 RunVU0C08_2D4ED8(): runs the VU0 microprogram 0xC08 on whatever VU0 registers are set.
// PS2RECOMP-QUIRK: the vcallms runs the VU0 microprogram through the runtime (executeVU0Microprogram), as
// PS2Recomp's code does; on the PS2 the VU0 runs it in parallel with the EE (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002d4ed8 {
PS2X_DECOMP(0x2D4ED8, RunVU0C08_2D4ED8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto lqc2 = [&](int v, uint32_t a) { // 128-bit load into VU0 vf (the low four address bits ignored)
        a &= ~0xFu;
        const uint64_t w[2] = {g.ld64(a), g.ld64(a + 8u)};
        std::memcpy(&ctx->vu0_vf[v], w, 16);
    };
    const auto sqc2 = [&](int v, uint32_t a) {
        a &= ~0xFu;
        uint64_t w[2];
        std::memcpy(w, &ctx->vu0_vf[v], 16);
        g.st64(a, w[0]);
        g.st64(a + 8u, w[1]);
    };
    const auto vcallms = [&](uint32_t address) { // PS2RECOMP-QUIRK: see the note at the top
        ctx->vu0_tpc = address;
        runtime->executeVU0Microprogram(rdram, ctx, address);
    };
    (void)lqc2;
    (void)sqc2;
    vcallms(0xC08u);
    retVoid(ctx);
}
} // namespace fn_002d4ed8

// ===== 0x2D4EE8 RunVU0Zero_2D4EE8 (was 002d4ee8_RunVU0Zero_2D4EE8.cpp) =====
// 0x2D4EE8 RunVU0Zero_2D4EE8(out, a, b): VU0 microprogram 0x0 on a (vf2) and b (vf3); stores its vf1 at out and
// returns its vi2.
// PS2RECOMP-QUIRK: the vcallms runs the VU0 microprogram through the runtime (executeVU0Microprogram), as
// PS2Recomp's code does; on the PS2 the VU0 runs it in parallel with the EE (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002d4ee8 {
PS2X_DECOMP(0x2D4EE8, RunVU0Zero_2D4EE8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto lqc2 = [&](int v, uint32_t a) { // 128-bit load into VU0 vf (the low four address bits ignored)
        a &= ~0xFu;
        const uint64_t w[2] = {g.ld64(a), g.ld64(a + 8u)};
        std::memcpy(&ctx->vu0_vf[v], w, 16);
    };
    const auto sqc2 = [&](int v, uint32_t a) {
        a &= ~0xFu;
        uint64_t w[2];
        std::memcpy(w, &ctx->vu0_vf[v], 16);
        g.st64(a, w[0]);
        g.st64(a + 8u, w[1]);
    };
    const auto vcallms = [&](uint32_t address) { // PS2RECOMP-QUIRK: see the note at the top
        ctx->vu0_tpc = address;
        runtime->executeVU0Microprogram(rdram, ctx, address);
    };
    lqc2(2, arg(ctx, 1));
    lqc2(3, arg(ctx, 2));
    vcallms(0x0u);
    sqc2(1, arg(ctx, 0));
    ret(ctx, static_cast<uint32_t>(ctx->vi[2])); // cfc2 v0, vi2
}
} // namespace fn_002d4ee8

// ===== 0x2D4F08 RunVU0C58_2D4F08 (was 002d4f08_RunVU0C58_2D4F08.cpp) =====
// 0x2D4F08 RunVU0C58_2D4F08(a, b): runs the VU0 microprogram 0xC58 and stores its vf13 at a and vf12 at b.
// PS2RECOMP-QUIRK: the vcallms runs the VU0 microprogram through the runtime (executeVU0Microprogram), as
// PS2Recomp's code does; on the PS2 the VU0 runs it in parallel with the EE (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include <cstring>
namespace fn_002d4f08 {
PS2X_DECOMP(0x2D4F08, RunVU0C58_2D4F08, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto lqc2 = [&](int v, uint32_t a) { // 128-bit load into VU0 vf (the low four address bits ignored)
        a &= ~0xFu;
        const uint64_t w[2] = {g.ld64(a), g.ld64(a + 8u)};
        std::memcpy(&ctx->vu0_vf[v], w, 16);
    };
    const auto sqc2 = [&](int v, uint32_t a) {
        a &= ~0xFu;
        uint64_t w[2];
        std::memcpy(w, &ctx->vu0_vf[v], 16);
        g.st64(a, w[0]);
        g.st64(a + 8u, w[1]);
    };
    const auto vcallms = [&](uint32_t address) { // PS2RECOMP-QUIRK: see the note at the top
        ctx->vu0_tpc = address;
        runtime->executeVU0Microprogram(rdram, ctx, address);
    };
    (void)lqc2;
    vcallms(0xC58u);
    sqc2(13, arg(ctx, 0));
    sqc2(12, arg(ctx, 1));
    retVoid(ctx);
}
} // namespace fn_002d4f08

// ===== 0x2D4F20 CarveTable2D4F20 (was 002d4f20_CarveTable2D4F20.cpp) =====
// 0x2D4F20 CarveTable2D4F20 (arena, count): carves a hash table out of the bump arena (arena +8 the next free byte, kept 16-byte aligned): a
// header (+0 buckets, +4 bucket count, +8 count, +0xC entries) and count 0x28-byte entries after it, cleared with
// 0x2B4A40 (memset); then the buckets, a power of two above count / 2 (1 when count < 2), cleared by 0x2B4A40 and
// again word by word. Returns the header
#include "decomp_d.h"
namespace fn_002d4f20 {
PS2X_DECOMP(0x2D4F20, CarveTable2D4F20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t arena = arg(ctx, 0), count = arg(ctx, 1);
    const uint32_t next = arena + 8, entryBytes = count * 0x28;
    auto align16 = [](uint32_t a) { return (a + 0xF) & 0xFFFFFFF0u; };
    const uint32_t header = align16(g.ld32(next));
    const uint32_t entries = align16((header + 0x1F) & 0xFFFFFFF0u);
    g.st32(next, entries);
    g.st32(header + 0xC, entries);
    jal(rdram, ctx, runtime, 0x2B4A40u, {entries, 0, entryBytes});
    g.st32(header + 8, count);
    g.st32(header + 4, 1);
    g.st32(next, align16(g.ld32(next) + entryBytes));
    uint32_t half = count >> 1;
    if (half != 0)
    {
        uint32_t buckets = 1;
        do
        {
            half >>= 1;
            buckets <<= 1;
        } while (half != 0);
        g.st32(header + 4, buckets);
    }
    const uint32_t table = align16(g.ld32(next));
    g.st32(next, table);
    g.st32(header + 0, table);
    jal(rdram, ctx, runtime, 0x2B4A40u, {table, 0, g.ld32(header + 4) << 2});
    const uint32_t buckets = g.ld32(header + 4);
    g.st32(next, align16(g.ld32(next) + (buckets << 2)));
    const uint32_t at = g.ld32(header + 0);
    for (uint32_t i = 0; i < buckets; ++i)
        g.st32(at + 4 * i, 0);
    ret(ctx, header);
}
} // namespace fn_002d4f20

// ===== 0x2D50D8 BuildEdgeHashTable (was 002d50d8_BuildEdgeHashTable.cpp) =====
// 0x2D50D8 BuildEdgeHashTable(table, list): fills the hash table (buckets +0, bucket count +4, a power of two;
// entries +0xC, 0x28 bytes each) from the nodes of the list (count +4, items +0x10, 0x28 bytes each; an item whose
// +0x18 has a low bit set is skipped; its nodes start at +4 and are chained by +0xDC). The buckets are cleared first
// (a count above 0x7FFFFFFF makes the game's unrolled loop run on in groups of four, copied as is). Each node takes the next entry: its two edge references
// (+0xB4 owner / +0xB8 index and +0xBC / +0xC0, 8 bytes each) go to +0 / +8, its point (+0..+8) to +0x14..+0x1C,
// and +0x20 gets the node's distance: dot(point, plane +0x00) when the first owner's set (owner +0x24, its bit
// words +0x60) has the bit of the owner's id (+0x20), otherwise -dot(point, plane +0x20) (plane = node +0xB0; also
// when the first index is 0xFFFF or the owner has no set); a distance below 0 is stored as 0. An edge key is
// (owner id << 5) + index, or index + 0x1FFFE0 when the index is 0xFFFF; the bucket is
// (key1 * 0x3FFD + key2) & (count - 1), and the entry is pushed onto it (next +0x24). Returns table.
// 0x40-byte frame: s3..s0 +0..+0x30 (saved, not used).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002d50d8 {
PS2X_DECOMP(0x2D50D8, BuildEdgeHashTable, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = reg(ctx, 4), list = reg(ctx, 5);
    Frame f(ctx, 0x40);
    const uint32_t sp = f.at(0);
    uint64_t saved[8]; // s0-s3
    std::memcpy(saved, &ctx->r[16], 8 * sizeof(uint64_t));
    const int slotOf[4] = {0x30, 0x20, 0x10, 0x00}; // s0..s3
    for (int i = 0; i < 4; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint32_t buckets = g.ld32(table + 4u);
    if (buckets != 0)
    {
        const uint32_t first = g.ld32(table);
        if (static_cast<int32_t>(buckets) > 0)
            for (uint32_t i = 0; i < buckets; ++i)
                g.st32(first + i * 4u, 0);
        else // the game's unrolled loop: one word, then groups of four while the index is below the count
        {
            g.st32(first, 0);
            for (uint32_t i = 1; i < buckets; i += 4u)
                for (uint32_t w = 0; w < 4; ++w)
                    g.st32(first + (i + w) * 4u, 0);
        }
    }
    const auto edgeKey = [&](uint32_t ref) {
        const uint32_t index = g.ld16(ref + 4u);
        if (index == 0xFFFFu)
            return index + 0x1FFFE0u;
        return (static_cast<uint32_t>(g.ld16(g.ld32(ref) + 0x20u)) << 5) + index;
    };
    const auto dot = [&](uint32_t p, uint32_t q) {
        return add_s(add_s(mul_s(g.ldf(p), g.ldf(q)), mul_s(g.ldf(p + 4u), g.ldf(q + 4u))),
                     mul_s(g.ldf(p + 8u), g.ldf(q + 8u)));
    };
    uint32_t used = 0;
    bool any = false;
    float f0 = 0.0f;
    for (uint32_t i = 0; i < g.ld32(list + 4u); ++i)
    {
        const uint32_t item = g.ld32(list + 0x10u) + i * 0x28u;
        if ((g.ld32(item + 0x18u) & 3u) != 0)
            continue;
        for (uint32_t node = g.ld32(item + 4u); node != 0; node = g.ld32(node + 0xDCu))
        {
            const uint32_t entry = g.ld32(table + 0xCu) + used * 0x28u;
            ++used;
            const uint32_t key1 = edgeKey(node + 0xB4u), key2 = edgeKey(node + 0xBCu);
            const uint32_t bucket = (key1 * 0x3FFDu + key2) & (g.ld32(table + 4u) - 1u);
            const uint32_t heads = g.ld32(table);
            const auto copy = [&](uint32_t to, uint32_t from, uint32_t words) {
                for (uint32_t w = 0; w < words; ++w)
                    g.st32(to + w * 4u, g.ld32(from + w * 4u));
            };
            copy(entry, node + 0xB4u, 2);
            copy(entry + 8u, node + 0xBCu, 2);
            const uint32_t p0 = g.ld32(node), p1 = g.ld32(node + 4u), p2 = g.ld32(node + 8u);
            g.st32(entry + 0x14u, p0);
            g.st32(entry + 0x18u, p1);
            g.st32(entry + 0x1Cu, p2);
            const uint32_t head = heads + bucket * 4u;
            bool inSet = false;
            if (g.ld16(node + 0xB8u) != 0xFFFFu)
            {
                const uint32_t owner = g.ld32(node + 0xB4u);
                if (const uint32_t set = g.ld32(owner + 0x24u); set != 0)
                {
                    const uint32_t id = g.ld16(owner + 0x20u);
                    inSet = (g.ld32(g.ld32(set + 0x60u) + (id >> 5) * 4u) & (1u << (id & 31u))) != 0;
                }
            }
            const uint32_t plane = g.ld32(node + 0xB0u);
            g.stf(entry + 0x20u, inSet ? dot(node, plane) : neg_s(dot(node, plane + 0x20u)));
            f0 = g.ldf(entry + 0x20u);
            any = true;
            if (lt_s(f0, 0.0f))
                g.st32(entry + 0x20u, 0);
            g.st32(entry + 0x24u, g.ld32(head));
            g.st32(head, entry);
        }
    }
    if (any)
        ctx->f[0] = f0;
    setReg(ctx, 2, table);
    retVoid(ctx);
}
} // namespace fn_002d50d8

// ===== 0x2D5388 LinkEdges2D5388 (was 002d5388_LinkEdges2D5388.cpp) =====
// 0x2D5388 LinkEdges2D5388 (table, mesh): for each of the mesh's +4 0x28-byte parts (+0x10; skipped when +0x18 bits 0-1 are set), walks its
// edges (+4, next +0xDC) and looks each one up in the hash table (+0 buckets, +4 a power of two; key = k1 * 0x3FFD + k2,
// where a u16 vertex key +0xB8 / +0xC0 counts as the owner's +0x20 index * 32 + key, or key + 0x1FFFE0 for 0xFFFF). Of
// the bucket's entries (+4 / +0xC keys, next +0x24) matching the two keys in either order, the one whose normal +0x14
// lies furthest along the edge's +0 vector (above the float at 0x6B3B78) gives its +0x20 to the edge's +0xD0 (else 0).
// Returns table
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002d5388 {
PS2X_DECOMP(0x2D5388, LinkEdges2D5388, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0), mesh = arg(ctx, 1);
    float *const f = ctx->f;
    const uint32_t parts = g.ld32(mesh + 4);
    if (parts == 0)
    {
        ret(ctx, table);
        return;
    }
    const uint32_t part0 = g.ld32(mesh + 0x10);
    const float floor = g.ldf(0x6B3B78u);
    auto key = [&](uint32_t edge, uint32_t at, uint32_t owner) {
        const uint32_t k = g.ld16(edge + at);
        return k == 0xFFFF ? k + 0x1FFFE0u : (g.ld16(g.ld32(edge + owner) + 0x20) << 5) + k;
    };
    for (uint32_t i = 0; i < parts; ++i)
    {
        const uint32_t part = part0 + 0x28 * i;
        if (g.ld32(part + 0x18) & 3)
            continue;
        for (uint32_t edge = g.ld32(part + 4); edge != 0; edge = g.ld32(edge + 0xDC))
        {
            float best = floor;
            g.st32(edge + 0xD0, 0);
            const uint32_t k1 = key(edge, 0xB8, 0xB4), k2 = key(edge, 0xC0, 0xBC);
            const uint32_t bucket = g.ld32(table) + (((k1 * 0x3FFD + k2) & (g.ld32(table + 4) - 1)) << 2);
            for (uint32_t e = g.ld32(bucket); e != 0; e = g.ld32(e + 0x24))
            {
                const uint32_t a = g.ld16(e + 4), b = g.ld16(e + 0xC);
                const uint32_t n1 = g.ld16(edge + 0xB8), n2 = g.ld16(edge + 0xC0);
                if (!((a == n1 && b == n2) || (a == n2 && b == n1)))
                    continue;
                const float x = mul_s(g.ldf(edge + 0), g.ldf(e + 0x14)), y = mul_s(g.ldf(edge + 4), g.ldf(e + 0x18));
                f[0] = g.ldf(e + 0x1C);
                const float along = add_s(add_s(x, y), mul_s(g.ldf(edge + 8), f[0]));
                if (lt_s(best, along))
                {
                    f[0] = g.ldf(e + 0x20);
                    g.stf(edge + 0xD0, f[0]);
                    best = along;
                }
            }
        }
    }
    ret(ctx, table);
}
} // namespace fn_002d5388

// ===== 0x2D5570 PoolSize2D5570 (was 002d5570_PoolSize2D5570.cpp) =====
// 0x2D5570 PoolSize2D5570 (n): bytes for a pool of n 0x28-byte items: the items rounded up to 16, + 0x10, + a table of p words
// rounded up to 16, p = 1 doubled once per bit of n / 2
#include "decomp_d.h"
namespace fn_002d5570 {
PS2X_DECOMP(0x2D5570, PoolSize2D5570, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t n = arg(ctx, 0);
    const uint32_t items = ((n * 0x28u + 0xF) & 0xFFFFFFF0u) + 0x10;
    uint32_t slots = 1;
    for (uint32_t m = n >> 1; m != 0; m >>= 1)
        slots <<= 1;
    ret(ctx, items + (((slots << 2) + 0xF) & 0xFFFFFFF0u));
}
} // namespace fn_002d5570

// ===== 0x2D5608 ScratchAlloc (was 002d5608_ScratchAlloc.cpp) =====
// 0x2D5608 AllocWorkBuffer (size): bump allocator in the scratchpad: if top (gp-0x74F4 word) + size fits below 0x70004000, top
// moves up by size rounded to 16 and the old top is returned; otherwise (or if the old top was 0) the alloc hook
// (0x7310D0)(size) is called and its result returned
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
#include "ps2x_work_12413.h" // port 12413
namespace fn_002d5608 {
PS2X_DECOMP(0x2D5608, AllocWorkBuffer, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kAllocHook = 0x7310D0u, kFreeHook = 0x7310D4u, kAllocTagged = 0x7310DCu;
    const uint32_t size = arg(ctx, 0);
    const uint32_t topVar = reg(ctx, 28) - 0x74F4;
    const uint32_t top = g.ld32(topVar);
    uint32_t block = 0;
    if (!ps2x_work_12413::heapOnly() && !(0x70004000u < top + size)) // port 12413: always the heap while 12409 is on
    {
        block = top;
        g.st32(topVar, top + ((size + 0xF) & ~0xFu));
    }
    if (block != 0)
    {
        ret(ctx, block);
        return;
    }
    // the hook also sees a2 = the old top and a3 = 0, as the game leaves them
    (static_cast<void>(jal(rdram, ctx, runtime, g.ld32(kAllocHook), {size, arg(ctx, 1), top, 0u})), retVoid(ctx));
}
} // namespace fn_002d5608

// ===== 0x2D5678 FrameAlloc (was 002d5678_FrameAlloc.cpp) =====
// 0x2D5678 AllocAlignedWorkBuffer (size, ...): takes size bytes (rounded up to 16) from the frame heap whose top is at gp-0x74F4, when it stays
// below 0x70004000; when that fails (or the top was 0) falls back to 0x2B4AD0 (a3 = the top, t0 = 0, as the game leaves them)
#include "decomp_d.h"
#include "ps2x_work_12413.h" // port 12413
namespace fn_002d5678 {
PS2X_DECOMP(0x2D5678, AllocAlignedWorkBuffer, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28), size = arg(ctx, 0);
    const uint32_t top = g.ld32(gp - 0x74F4);
    uint32_t block = 0;
    if (!ps2x_work_12413::heapOnly() && !(0x70004000u < top + size)) // port 12413: always the heap while 12409 is on
    {
        block = top;
        g.st32(gp - 0x74F4, top + ((size + 0xF) & ~0xFu));
    }
    if (block != 0)
    {
        ret(ctx, block);
        return;
    }
    setReg(ctx, 7, top);
    setReg64(ctx, 8, 0);
    jal(rdram, ctx, runtime, 0x2B4AD0u);
    retVoid(ctx);
}
} // namespace fn_002d5678

// ===== 0x2D56E0 SetGpWord74F4To70000000 (was 002d56e0_SetGpWord74F4To70000000.cpp) =====
// 0x2D56E0 StartWorldScratchTop(): the word at gp-0x74F4 = 0x70000000 (the scratchpad address); returns it.
#include "ps2x_decomp.h"
#include "ps2x_work_12409.h" // port 12409
namespace fn_002d56e0 {
PS2X_DECOMP(0x2D56E0, StartWorldScratchTop, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t gp = reg(ctx, 28);
    const uint32_t top = ps2x_work_12409::worldScratchTop(); // port 12409: 0 = the heap (was the scratchpad 0x70000000)
    g.st32(gp - 0x74F4, top);
    ret(ctx, top);
}
} // namespace fn_002d56e0

// ===== 0x2D56F0 SetListenerObject (was 002d56f0_SetListenerObject.cpp) =====
// 0x2D56F0 SetListenerObject (obj): unless obj is already the one at 0x683034: on the listener 0x297330(0) it does 0x297708(l, 0, 0),
// sets flag 0x40, 0x297618(l, obj) and 0x297708(l, 0, 0) again, then remembers obj; 1 when it changed, else 0
#include "decomp_d.h"
namespace fn_002d56f0 {
PS2X_DECOMP(0x2D56F0, SetListenerObject, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    if (sext(g.ld32(0x683034u)) == obj64)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x297330u, {0u});
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0);
    jal(rdram, ctx, runtime, 0x297708u);
    const uint32_t l = jal(rdram, ctx, runtime, 0x297330u, {0u});
    const uint32_t flags = g.ld32(l) | 0x40u;
    setReg(ctx, 4, 0);
    g.st32(l, flags);
    jal(rdram, ctx, runtime, 0x297330u);
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg64(ctx, 5, obj64);
    jal(rdram, ctx, runtime, 0x297618u);
    jal(rdram, ctx, runtime, 0x297330u, {0u});
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0);
    jal(rdram, ctx, runtime, 0x297708u);
    g.st32(0x683034u, static_cast<uint32_t>(obj64));
    ret(ctx, 1);
}
} // namespace fn_002d56f0

// ===== 0x2D5790 TransformSymmetric3x3 (was 002d5790_TransformSymmetric3x3.cpp) =====
// 0x2D5790 TransformSymmetric3x3(out, a, m): out = m^T * a^T * m for 3x3 matrices, a packed (rows of 3 floats,
// stride 0xC), m in a matrix (rows stride 0x10), out packed. The product t = a * m is kept on the stack transposed
// (column j of t at +j*0x10). Each element is (x0*y0 + x1*y1) + x2*y2. Then the off-diagonal pairs of out are
// replaced by their average ((out[i][j] + out[j][i]) * 0.5), which makes out symmetric. m is read again from memory
// for every element after the first, as the game does (out may be m). f0 = 0.5 afterwards.
// 0x30-byte frame: t^T +0..+0x28 (no calls, no ra).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002d5790 {
PS2X_DECOMP(0x2D5790, TransformSymmetric3x3, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t out = reg(ctx, 4), a = reg(ctx, 5), m = reg(ctx, 6);
    Frame f(ctx, 0x30);
    const uint32_t sp = f.at(0);
    const auto dot = [](float x0, float y0, float x1, float y1, float x2, float y2) {
        return add_s(add_s(mul_s(x0, y0), mul_s(x1, y1)), mul_s(x2, y2));
    };
    const auto M = [&](uint32_t r, uint32_t c) { return g.ldf(m + r * 0x10u + c * 4u); };
    // m is all read before anything is stored
    float mm[3][3];
    for (uint32_t r = 0; r < 3; ++r)
        for (uint32_t c = 0; c < 3; ++c)
            mm[r][c] = M(r, c);
    float t[3][3]; // t[i][j] = (a * m)[i][j]
    for (uint32_t i = 0; i < 3; ++i)
    {
        const float a0 = g.ldf(a + i * 0xCu), a1 = g.ldf(a + i * 0xCu + 4u), a2 = g.ldf(a + i * 0xCu + 8u);
        for (uint32_t j = 0; j < 3; ++j)
            t[i][j] = dot(a0, mm[0][j], a1, mm[1][j], a2, mm[2][j]);
    }
    for (uint32_t j = 0; j < 3; ++j)
        for (uint32_t i = 0; i < 3; ++i)
            g.stf(sp + j * 0x10u + i * 4u, t[i][j]);
    float o[3][3];
    for (uint32_t j = 0; j < 3; ++j)
        for (uint32_t c = 0; c < 3; ++c)
        {
            const bool first = j == 0 && c == 0;
            o[j][c] = dot(t[0][j], first ? mm[0][0] : M(0, c), t[1][j], first ? mm[1][0] : M(1, c), t[2][j],
                          first ? mm[2][0] : M(2, c));
            g.stf(out + j * 0xCu + c * 4u, o[j][c]);
        }
    const float half = fbits(0x3F000000u);
    const float o01 = mul_s(add_s(o[0][1], o[1][0]), half);
    const float o02 = mul_s(add_s(o[0][2], o[2][0]), half);
    const float o12 = mul_s(add_s(o[1][2], o[2][1]), half);
    g.stf(out + 4u, o01);
    g.stf(out + 8u, o02);
    g.stf(out + 0x14u, o12);
    g.stf(out + 0xCu, o01);
    g.stf(out + 0x18u, o02);
    g.stf(out + 0x1Cu, o12);
    ctx->f[0] = half;
    retVoid(ctx);
}
} // namespace fn_002d5790

// ===== 0x2D5A30 CombineBodyInertia (was 002d5a30_CombineBodyInertia.cpp) =====
// 0x2D5A30 CombineBodyInertia(bodies, count, inertiaOut, centerOut, keepCenter): the total mass, centre of mass and
// inertia of count bodies (0x60 bytes each). Returns the total mass in f0.
//   Three work arrays come from the alloc hook (0x730FC8 +0x108, tag 0x10900): centres (0xC each), masses (4) and
//   local inertias (0x1C). 0x2A9380(body, &inertia[i], &centre[i]) gives each body's mass (stored in masses[i]).
//   Unless keepCenter, centerOut is zeroed first, gets the mass-weighted sum of the centres and is divided by the
//   total (times 1 / total); with keepCenter set it is left as given and used as it is.
//   A total at or below FLT_MIN (also no bodies): inertiaOut gets +0/+4/+8/+0x18 = 1.0f and +0xC/+0x10/+0x14 = 0,
//   and 0 is returned (read back from +0xC).
//   Otherwise each body with a mass above 0: 0x2B3020(&local, inertia[i]) unpacks its inertia, 0x2D5790(&world,
//   &local, body) turns it, and the sum on the stack gets world * (mass / total) plus the parallel-axis term
//   P * (-mass / total), P = {-dy*dy - dz*dz, dx*dy, dx*dz; dx*dy, -dx*dx - dz*dz, dy*dz; dx*dz, dy*dz,
//   -dy*dy - dx*dx}, d = centre[i] - centerOut. 0x2B4030(inertiaOut, &sum) stores the sum.
//   The arrays go back through the free hook (+0x10C) in the order they were made.
// The game runs the first loop two bodies at a time (one body first when the count is odd); the count is a full
// 32-bit value compared unsigned (only counts below 0x80000000 are meant).
// 0x1A0-byte frame: the sum +0 (3x3, packed), local +0x30, world +0x60, P +0x90, d +0xC0, the arguments +0xD0..+0xDC,
// the arrays +0xE0 / +0xE4 / +0xE8, ra +0xF0, fp, s7..s0 +0x100..+0x180, f20 / f21 +0x190 / +0x198.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"
namespace fn_002d5a30 {
PS2X_DECOMP(0x2D5A30, CombineBodyInertia, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t bodies = reg(ctx, 4), count = reg(ctx, 5), inertiaOut = reg(ctx, 6), center = reg(ctx, 7);
    const uint32_t keepCenter = reg(ctx, 8);
    Frame f(ctx, 0x1A0);
    const uint32_t sp = f.at(0);
    uint64_t saved[18]; // s0-s7, fp
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    std::memcpy(saved + 16, &ctx->r[30], 2 * sizeof(uint64_t));
    const int slotOf[8] = {0x180, 0x170, 0x160, 0x150, 0x140, 0x130, 0x120, 0x110}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x100u, saved[16]);
    g.st64(sp + 0x108u, saved[17]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0xF0u, ra);
    const float f20 = ctx->f[20], f21 = ctx->f[21];
    g.stf(sp + 0x190u, f20);
    g.stf(sp + 0x198u, f21);
    g.st32(sp + 0xD0u, bodies);
    g.st32(sp + 0xD4u, count);
    g.st32(sp + 0xD8u, inertiaOut);
    g.st32(sp + 0xDCu, keepCenter);
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg(ctx, 2); };
    constexpr uint32_t kHooks = 0x730FC8u; // +0x108 alloc, +0x10C free
    const auto alloc = [&](uint32_t size) {
        setReg(ctx, 4, size);
        setReg(ctx, 5, 0x10900u);
        return fn(g.ld32(kHooks + 0x108u));
    };
    if (keepCenter == 0)
    {
        g.stf(center + 8u, 0.0f);
        g.stf(center + 4u, 0.0f);
        g.stf(center, 0.0f);
    }
    for (uint32_t i = 0; i < 9; ++i)
        g.stf(sp + i * 4u, 0.0f);
    setReg(ctx, 3, 0x730000u); // v1
    const uint32_t centres = alloc(count * 0xCu);
    g.st32(sp + 0xE0u, centres);
    const uint32_t masses = alloc(count << 2);
    g.st32(sp + 0xE4u, masses);
    const uint32_t inertias = alloc(count * 0x1Cu);
    g.st32(sp + 0xE8u, inertias);

    float total = 0.0f;
    for (uint32_t i = 0; i < count; ++i)
    {
        const uint32_t c = centres + i * 0xCu;
        setReg(ctx, 4, bodies + i * 0x60u);
        setReg(ctx, 5, inertias + i * 0x1Cu);
        setReg(ctx, 6, c);
        call(rdram, ctx, runtime, 0x2A9380u);
        const float mass = ctx->f[0];
        g.stf(masses + i * 4u, mass);
        total = add_s(total, mass);
        if (keepCenter == 0)
        {
            g.stf(center, add_s(g.ldf(center), mul_s(g.ldf(c), mass)));
            g.stf(center + 4u, add_s(g.ldf(center + 4u), mul_s(g.ldf(c + 4u), g.ldf(masses + i * 4u))));
            g.stf(center + 8u, add_s(g.ldf(center + 8u), mul_s(g.ldf(c + 8u), g.ldf(masses + i * 4u))));
        }
    }

    if (le_s(total, fbits(0x00800000u))) // FLT_MIN
    {
        g.stf(inertiaOut, 1.0f);
        g.stf(inertiaOut + 4u, 1.0f);
        g.stf(inertiaOut + 8u, 1.0f);
        g.st32(inertiaOut + 0xCu, 0);
        g.stf(inertiaOut + 0x18u, 1.0f);
        g.st32(inertiaOut + 0x10u, 0);
        g.st32(inertiaOut + 0x14u, 0);
        total = g.ldf(inertiaOut + 0xCu);
    }
    else
    {
        if (keepCenter == 0)
        {
            const float inv = div_s(1.0f, total);
            const float x = g.ldf(center), y = g.ldf(center + 4u), z = g.ldf(center + 8u);
            g.stf(center, mul_s(x, inv));
            g.stf(center + 8u, mul_s(z, inv));
            g.stf(center + 4u, mul_s(y, inv));
        }
        const uint32_t local = sp + 0x30u, world = sp + 0x60u, P = sp + 0x90u, d = sp + 0xC0u;
        // sum[k] += v[k] * s for the six elements +0xC..+0x20 of a matrix v
        const auto addLower = [&](uint32_t v, float s) {
            for (uint32_t k = 3; k < 9; ++k)
                g.stf(sp + k * 4u, add_s(g.ldf(sp + k * 4u), mul_s(g.ldf(v + k * 4u), s)));
        };
        for (uint32_t i = 0; i < count; ++i)
        {
            const uint32_t mass = masses + i * 4u, c = centres + i * 0xCu;
            if (!lt_s(0.0f, g.ldf(mass)))
                continue;
            setReg(ctx, 4, local);
            setReg(ctx, 5, inertias + i * 0x1Cu);
            call(rdram, ctx, runtime, 0x2B3020u);
            setReg(ctx, 4, world);
            setReg(ctx, 5, local);
            setReg(ctx, 6, bodies + i * 0x60u);
            call(rdram, ctx, runtime, 0x2D5790u);
            const float share = div_s(g.ldf(mass), total);
            for (uint32_t k = 0; k < 3; ++k)
                g.stf(sp + k * 4u, add_s(g.ldf(sp + k * 4u), mul_s(g.ldf(world + k * 4u), share)));
            addLower(world, share);
            const float dx = sub_s(g.ldf(c), g.ldf(center));
            g.stf(d, dx);
            const float dy = sub_s(g.ldf(c + 4u), g.ldf(center + 4u));
            g.stf(d + 4u, dy);
            const float dz = sub_s(g.ldf(c + 8u), g.ldf(center + 8u));
            g.stf(d + 8u, dz);
            const float yy = mul_s(neg_s(dy), dy), zz = mul_s(dz, dz);
            const float p0 = sub_s(yy, zz), p1 = mul_s(dx, dy), p2 = mul_s(dx, dz);
            const float p4 = sub_s(mul_s(neg_s(dx), dx), zz), p5 = mul_s(dy, dz), p8 = sub_s(yy, mul_s(dx, dx));
            g.stf(P + 0x14u, p5);
            g.stf(P + 0x18u, p2);
            g.stf(P + 0x20u, p8);
            g.stf(P + 0x10u, p4);
            g.stf(P + 0xCu, p1);
            g.stf(P, p0);
            g.stf(P + 4u, p1);
            g.stf(P + 8u, p2);
            g.stf(P + 0x1Cu, p5);
            const float s = div_s(neg_s(g.ldf(mass)), total);
            const float q1 = mul_s(p1, s);
            g.stf(sp, add_s(g.ldf(sp), mul_s(p0, s)));
            g.stf(sp + 4u, add_s(g.ldf(sp + 4u), q1));
            g.stf(sp + 8u, add_s(g.ldf(sp + 8u), mul_s(p2, s)));
            g.stf(sp + 0xCu, add_s(g.ldf(sp + 0xCu), q1));
            for (uint32_t k = 4; k < 9; ++k)
                g.stf(sp + k * 4u, add_s(g.ldf(sp + k * 4u), mul_s(g.ldf(P + k * 4u), s)));
        }
        setReg(ctx, 4, inertiaOut);
        setReg(ctx, 5, sp);
        call(rdram, ctx, runtime, 0x2B4030u);
    }
    setReg(ctx, 5, 0x730000u); // a1
    setReg(ctx, 4, centres);
    fn(g.ld32(kHooks + 0x10Cu));
    setReg(ctx, 4, masses);
    fn(g.ld32(kHooks + 0x10Cu));
    setReg(ctx, 4, inertias);
    fn(g.ld32(kHooks + 0x10Cu));
    ctx->f[0] = total;
    std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
    std::memcpy(&ctx->r[30], saved + 16, 2 * sizeof(uint64_t));
    setReg64(ctx, 31, ra);
    ctx->f[20] = g.ldf(sp + 0x190u);
    ctx->f[21] = g.ldf(sp + 0x198u);
    retVoid(ctx);
}
} // namespace fn_002d5a30

// ===== 0x2D6060 CallField402D68E8Return1 (was 002d6060_CallField402D68E8Return1.cpp) =====
// 0x2D6060 CallField402D68E8Return1 (obj, ...): calls 0x2D68E8(obj->+0x40, the rest unchanged); returns 1
#include "decomp_d.h"
namespace fn_002d6060 {
PS2X_DECOMP(0x2D6060, CallField402D68E8Return1, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    jal(rdram, ctx, runtime, 0x2D68E8u, {g.ld32(arg(ctx, 0) + 0x40)});
    ret(ctx, 1);
}
} // namespace fn_002d6060

// ===== 0x2D6080 ConstructWithVtable6AED28 (was 002d6080_ConstructWithVtable6AED28.cpp) =====
// 0x2D6080 ConstructWithVtable6AED28 (obj, value): base constructor 0x2AA1C8(obj, 0x6AED28), clears obj->+0x40, then
// 0x2D60D0(obj, value); returns obj
#include "decomp_d.h"
namespace fn_002d6080 {
PS2X_DECOMP(0x2D6080, ConstructWithVtable6AED28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x2AA1C8u, {obj, 0x6AED28u});
    g.st32(obj + 0x40, 0);
    jal(rdram, ctx, runtime, 0x2D60D0u, {obj, value});
    ret(ctx, obj);
}
} // namespace fn_002d6080

// ===== 0x2D60D0 SetChild40 (was 002d60d0_SetChild40.cpp) =====
// 0x2D60D0 SetChild40 (obj, child): 0x2D6988(child), 0x2D68E8(the old child) when there was one, then obj->+0x40 = child;
// returns 1
#include "decomp_d.h"
namespace fn_002d60d0 {
PS2X_DECOMP(0x2D60D0, SetChild40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), child = arg(ctx, 1);
    jal(rdram, ctx, runtime, 0x2D6988u, {child});
    const uint32_t old = g.ld32(obj + 0x40);
    if (old != 0)
        jal(rdram, ctx, runtime, 0x2D68E8u, {old});
    g.st32(obj + 0x40, child);
    ret(ctx, 1);
}
} // namespace fn_002d60d0

// ===== 0x2D6120 GetField40 (was 002d6120_GetField40.cpp) =====
// 0x2D6120 GetField40 (obj): returns obj->+0x40
#include "decomp_d.h"
namespace fn_002d6120 {
PS2X_DECOMP(0x2D6120, GetField40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 0x40));
}
} // namespace fn_002d6120

// ===== 0x2D6128 GetBounds30 (was 002d6128_GetBounds30.cpp) =====
// 0x2D6128 GetBounds30 (obj, out): with inner = obj->+0x40: 0 unless bit 3 of inner->+0x70 is set and inner->+4 is set; then
// copies 16 bytes from inner + 0x30 to out and returns out
#include "decomp_d.h"
namespace fn_002d6128 {
PS2X_DECOMP(0x2D6128, GetBounds30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t inner = g.ld32(arg(ctx, 0) + 0x40);
    if ((g.ld32(inner + 0x70) & 8u) == 0 || g.ld32(inner + 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t out = arg(ctx, 1);
    const uint64_t lo = g.ldu64(inner + 0x30), hi = g.ldu64(inner + 0x38);
    g.stu64(out, lo);
    g.stu64(out + 8, hi);
    setReg64(ctx, 2, reg64(ctx, 5));
    retVoid(ctx);
}
} // namespace fn_002d6128

// ===== 0x2D6180 GetEffectBoundsB (was 002d6180_GetEffectBoundsB.cpp) =====
// 0x2D6180 GetEffectBoundsB (fx, &box, &centre): with e = fx->+0x40, a negative radius e->+0x40 is first worked out with
// 0x2D5A30(e->+0x0, e->+0x4, e + 0x50, e + 0x44, t0 = 0); then box = the 28 bytes at e + 0x50,
// centre = the 12 at e + 0x44; returns the radius
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002d6180 {
PS2X_DECOMP(0x2D6180, GetEffectBoundsB, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t box = arg(ctx, 1), centre = arg(ctx, 2);
    const uint32_t e = g.ld32(arg(ctx, 0) + 0x40);
    if (lt_s(g.ldf(e + 0x40), 0.0f))
    {
        setReg(ctx, 8, 0);
        jal(rdram, ctx, runtime, 0x2D5A30u, {g.ld32(e + 0x0), g.ld32(e + 0x4), e + 0x50, e + 0x44});
        g.stf(e + 0x40, ctx->f[0]);
    }
    const uint64_t b0 = g.ldu64(e + 0x50), b1 = g.ldu64(e + 0x58), b2 = g.ldu64(e + 0x60);
    const uint32_t b3 = g.ld32(e + 0x68);
    g.stu64(box, b0);
    g.stu64(box + 8, b1);
    g.stu64(box + 0x10, b2);
    g.st32(box + 0x18, b3);
    const uint64_t c0 = g.ldu64(e + 0x44);
    const uint32_t c1 = g.ld32(e + 0x4C);
    g.stu64(centre, c0);
    g.st32(centre + 8, c1);
    ctx->f[0] = g.ldf(e + 0x40);
    setReg64(ctx, 2, c0);
    retVoid(ctx);
}
} // namespace fn_002d6180

// ===== 0x2D6240 GetTransformedPair10 (was 002d6240_GetTransformedPair10.cpp) =====
// 0x2D6240 GetTransformedPair10 (obj, matrix, unused, out): with inner = obj->+0x40: 0 unless bit 2 of inner->+0x70 is set; then copies
// two quadwords from inner + 0x10 to out and, when matrix != 0, 0x2B3678(out, out, matrix); returns out
#include "decomp_d.h"
namespace fn_002d6240 {
PS2X_DECOMP(0x2D6240, GetTransformedPair10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t inner = g.ld32(arg(ctx, 0) + 0x40), out = arg(ctx, 3);
    const uint64_t matrix = reg64(ctx, 5);
    if ((g.ld32(inner + 0x70) & 4u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    for (uint32_t o = 0; o < 0x20; o += 0x10)
    {
        const uint32_t s = (inner + 0x10 + o) & ~0xFu, d = (out + o) & ~0xFu;
        const uint64_t lo = g.ld64(s), hi = g.ld64(s + 8);
        g.st64(d, lo);
        g.st64(d + 8, hi);
    }
    if (matrix != 0)
        jal(rdram, ctx, runtime, 0x2B3678u, {out, out, static_cast<uint32_t>(matrix)});
    ret(ctx, out);
}
} // namespace fn_002d6240

// ===== 0x2D62A0 ForwardField40To2D69C0 (was 002d62a0_ForwardField40To2D69C0.cpp) =====
// 0x2D62A0 ForwardField40To2D69C0 (obj, ...): returns 0x2D69C0(obj->+0x40, the other arguments unchanged)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002d62a0 {
PS2X_DECOMP(0x2D62A0, ForwardField40To2D69C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2D69C0u, {g.ld32(arg(ctx, 0) + 0x40)})), retVoid(ctx));
}
} // namespace fn_002d62a0

// ===== 0x2D62C0 ReturnFalse2D62C0 (was 002d62c0_ReturnFalse2D62C0.cpp) =====
// 0x2D62C0 ReturnFalse2D62C0 (): an empty handler: returns 0
#include "decomp_d.h"
namespace fn_002d62c0 {
PS2X_DECOMP(0x2D62C0, ReturnFalse2D62C0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0);
}
} // namespace fn_002d62c0

// ===== 0x2D62C8 ReturnFalse2D62C8 (was 002d62c8_ReturnFalse2D62C8.cpp) =====
// 0x2D62C8 ReturnFalse2D62C8 (): an empty handler: returns 0
#include "decomp_d.h"
namespace fn_002d62c8 {
PS2X_DECOMP(0x2D62C8, ReturnFalse2D62C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0);
}
} // namespace fn_002d62c8

// ===== 0x2D62D0 Forward2D62D0To2AA240 (was 002d62d0_Forward2D62D0To2AA240.cpp) =====
// 0x2D62D0 Forward2D62D0To2AA240 (...): calls 0x2AA240 with the same arguments and returns its v0
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"
namespace fn_002d62d0 {
PS2X_DECOMP(0x2D62D0, Forward2D62D0To2AA240, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2AA240u)), retVoid(ctx));
}
} // namespace fn_002d62d0

// ===== 0x2D62F0 GetNearestModelExtent (was 002d62f0_GetNearestModelExtent.cpp) =====
// 0x2D62F0 GetNearestModelExtent (fx): over the models of e = fx->+0x40 (+0 array of 0x60-byte models, +4 count): d = the model class's +0x24
// slot (model) + 2 * model->+0x4C; returns the smallest positive d below the start value at gp-0x7D68
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002d62f0 {
PS2X_DECOMP(0x2D62F0, GetNearestModelExtent, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t e = g.ld32(arg(ctx, 0) + 0x40);
    float best = g.ldf(0x6BB070u - 0x7D68u);
    for (uint32_t i = 0; i < g.ld32(e + 4); ++i)
    {
        const uint32_t model = g.ld32(e) + i * 0x60;
        jal(rdram, ctx, runtime, g.ld32(g.ld32(model + 0x5C) + 0x24), {model});
        const float r = g.ldf(g.ld32(e) + i * 0x60 + 0x4C);
        ctx->f[1] = add_s(r, r);
        ctx->f[0] = add_s(ctx->f[0], ctx->f[1]);
        if (lt_s(0.0f, ctx->f[0]) && lt_s(ctx->f[0], best))
            best = ctx->f[0];
    }
    ctx->f[0] = best;
    ret(ctx, 0); // v0 is left holding the loop test (0)
}
} // namespace fn_002d62f0

// ===== 0x2D63B0 FindNearestHit (was 002d63b0_FindNearestHit.cpp) =====
// 0x2D63B0 FindNearestHit (obj, from, to, best): casts the segment from-to (copied to the stack) against each shape of obj's list (+0x40,
// count 0x2D69A0, shape 0x2D69A8(list, i)) with 0x2A9550(shape, 0, &from, &to, &hit); a hit nearer than best's (+0x1C)
// replaces best (32 bytes); best->+0 = obj at the end; returns whether any hit replaced it
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002d63b0 {
PS2X_DECOMP(0x2D63B0, FindNearestHit, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xD0);
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64), from = arg(ctx, 1), to = arg(ctx, 2), best = arg(ctx, 3);
    const uint32_t list = g.ld32(obj + 0x40);
    const uint32_t a = frame.at(0), b = frame.at(0x10), hit = frame.at(0x20);
    uint32_t found = 0;
    for (uint32_t i = 0;;)
    {
        setReg(ctx, 4, list);
        jal(rdram, ctx, runtime, 0x2D69A0u);
        if (!(i < static_cast<uint64_t>(reg64(ctx, 2))))
            break;
        const uint64_t fxy = g.ldu64(from);
        const uint32_t fz = g.ld32(from + 8);
        g.stu64(a, fxy);
        g.st32(a + 8, fz);
        const uint64_t txy = g.ldu64(to);
        const uint32_t tz = g.ld32(to + 8);
        g.stu64(b, txy);
        g.st32(b + 8, tz);
        setReg(ctx, 4, list);
        setReg(ctx, 5, i);
        setReg64(ctx, 6, txy);
        setReg(ctx, 7, tz);
        jal(rdram, ctx, runtime, 0x2D69A8u);
        setReg64(ctx, 4, reg64(ctx, 2));
        setReg(ctx, 5, 0);
        setReg(ctx, 6, a);
        setReg(ctx, 7, b);
        setReg(ctx, 8, hit);
        jal(rdram, ctx, runtime, 0x2A9550u);
        const float t = g.ldf(hit + 0x1C);
        if (reg64(ctx, 2) != 0)
        {
            ctx->f[0] = g.ldf(best + 0x1C);
            if (lt_s(t, ctx->f[0]))
            {
                const uint64_t h0 = g.ldu64(hit), h1 = g.ldu64(hit + 8), h2 = g.ldu64(hit + 0x10), h3 = g.ldu64(hit + 0x18);
                g.stu64(best, h0);
                g.stu64(best + 8, h1);
                g.stu64(best + 0x10, h2);
                g.stu64(best + 0x18, h3);
                setReg64(ctx, 5, h1);
                setReg64(ctx, 6, h2);
                setReg64(ctx, 7, h3);
                found = 1;
            }
        }
        i++;
    }
    g.st32(best, obj);
    ret(ctx, found);
}
} // namespace fn_002d63b0

// ===== 0x2D6500 UpdateGroupBounds2D6500 (was 002d6500_UpdateGroupBounds2D6500.cpp) =====
// 0x2D6500 UpdateGroupBounds2D6500 (group): recomputes the bounds of a group (see CreateGroup2D6758: +0 its 0x60-byte items, +4 their count).
// Sets flags +0x70 bits 2 and 3 (clears bit 1), joins the boxes of the items that have one (0x2A9CC0(item, 0, 1, box);
// the first is copied, the rest merged by 0x2B4168) into +0x10 / +0x20, and from that box makes a sphere (centre the
// box's +0x10 corner plus half the difference, radius half the largest difference). With no box, bit 2 is cleared. Then
// joins the items' spheres (0x2A9218(item, 0, sphere); merged by 0x2B4428) into that sphere and stores it at +0x30; with
// none, bit 3 is cleared. +0x40 = -1.0. The found count is not reset between the two passes, so a first sphere is merged
// with the box's (or, with no box, with stale stack); copied as the game does it
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "decomp_d.h"
#include "mpeg_mmi.h" // 128-bit MMI helpers of the MPEG picture code (1115)
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
namespace fn_002d6500 {
PS2X_DECOMP(0x2D6500, UpdateGroupBounds2D6500, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    using namespace mpeg_mmi;
    const Guest g{rdram, ctx, runtime};
    const uint32_t group = arg(ctx, 0);
    float *const f = ctx->f;
    const Frame frame(ctx, 0xF0);
    // the boxes are copied as two Quads (lq / sq, which drop the low 4 address bits)
    const uint32_t box = frame.at(0), itemBox = frame.at(0x20), sphere = frame.at(0x40), itemSphere = frame.at(0x50), size = frame.at(0x60);
    g.st32(group + 0x70, (g.ld32(group + 0x70) | 0xC) & 0xFFFFFFFDu);
    uint32_t found = 0;
    uint32_t item = g.ld32(group + 0);
    for (uint32_t i = 0; i < g.ld32(group + 4); ++i, item += 0x60)
    {
        jal(rdram, ctx, runtime, 0x2A9CC0u, {item, 0, 1, itemBox});
        if (reg64(ctx, 2) == 0)
            continue;
        if (++found == 1)
        {
            mpeg_mmi::sq(g, box + 0, mpeg_mmi::lq(g, itemBox + 0));
            mpeg_mmi::sq(g, box + 0x10, mpeg_mmi::lq(g, itemBox + 0x10));
        }
        else
            jal(rdram, ctx, runtime, 0x2B4168u, {box, box, itemBox});
    }
    if (found != 0)
    {
        mpeg_mmi::sq(g, group + 0x10, mpeg_mmi::lq(g, box + 0));
        mpeg_mmi::sq(g, group + 0x20, mpeg_mmi::lq(g, box + 0x10));
        const float dx = sub_s(g.ldf(box + 0), g.ldf(box + 0x10));
        const float dy = sub_s(g.ldf(box + 4), g.ldf(box + 0x14));
        const float dz = sub_s(g.ldf(box + 8), g.ldf(box + 0x18));
        g.stf(size + 0, dx);
        g.stf(size + 4, dy);
        g.stf(size + 8, dz);
        const float half = 0.5f;
        g.stf(sphere + 0, add_s(g.ldf(box + 0x10), mul_s(dx, half)));
        g.stf(sphere + 4, add_s(g.ldf(box + 0x14), mul_s(dy, half)));
        g.stf(sphere + 8, add_s(g.ldf(box + 0x18), mul_s(dz, half)));
        g.stf(sphere + 0xC, mul_s(max_s(dx, max_s(dy, dz)), half));
    }
    else
        g.st32(group + 0x70, g.ld32(group + 0x70) & 0xFFFFFFFBu);
    item = g.ld32(group + 0);
    for (uint32_t i = 0; i < g.ld32(group + 4); ++i, item += 0x60)
    {
        jal(rdram, ctx, runtime, 0x2A9218u, {item, 0, itemSphere});
        if (reg64(ctx, 2) == 0)
            continue;
        if (++found == 1) // only when no item had a box
            for (uint32_t o = 0; o < 0x10; o += 4)
                g.st32(sphere + o, g.ld32(itemSphere + o));
        else
            jal(rdram, ctx, runtime, 0x2B4428u, {sphere, sphere, itemSphere});
    }
    if (found != 0)
    {
        for (uint32_t o = 0; o < 0x10; o += 4)
            g.st32(group + 0x30 + o, g.ld32(sphere + o));
        setReg64(ctx, 2, g.ld64(sphere + 0)); // left in v0 by the game's ldl / ldr copy
    }
    else
    {
        g.st32(group + 0x70, g.ld32(group + 0x70) & 0xFFFFFFF7u);
        setReg(ctx, 2, 0xFFFFFFF7u);
    }
    f[0] = -1.0f;
    g.stf(group + 0x40, f[0]);
    retVoid(ctx);
}
} // namespace fn_002d6500

// ===== 0x2D6758 CreateGroup2D6758 (was 002d6758_CreateGroup2D6758.cpp) =====
// 0x2D6758 CreateGroup2D6758 (count): allocates a 0x80-byte group through the allocator hook at 0x7310D0 (0x80, 0x30900), +4 = count, +0 an
// array of count 0x60-byte items (0x2B4AD0(count * 0x60, 0x10, 0x30900)), each set up by 0x2D6B18. Then clears the three
// vectors +0x10 / +0x20 / +0x30 and +0x3C, +0x6C = 1, +0x70 = 2, +0x40 = -1.0. Returns the group
#include "decomp_d.h"
namespace fn_002d6758 {
PS2X_DECOMP(0x2D6758, CreateGroup2D6758, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t count = arg(ctx, 0);
    const uint32_t group = jal(rdram, ctx, runtime, g.ld32(0x7310D0u), {0x80, 0x30900u});
    g.st32(group + 4, count);
    g.st32(group + 0, jal(rdram, ctx, runtime, 0x2B4AD0u, {count * 0x60, 0x10, 0x30900u}));
    for (uint32_t i = 0; i < count; ++i)
        jal(rdram, ctx, runtime, 0x2D6B18u, {g.ld32(group + 0) + i * 0x60});
    g.st32(group + 0x3C, 0);
    const float zero = g.ldf(group + 0x3C);
    for (const uint32_t off : {0x34u, 0x38u, 0x30u, 0x24u, 0x28u, 0x20u, 0x14u, 0x18u})
        g.stf(group + off, zero);
    g.st32(group + 0x6C, 1);
    g.st32(group + 0x70, 2);
    g.stf(group + 0x10, zero);
    g.stf(group + 0x40, -1.0f);
    ctx->f[0] = zero;
    ctx->f[1] = -1.0f;
    ret(ctx, group);
}
} // namespace fn_002d6758

// ===== 0x2D68E8 ReleaseModelSet (was 002d68e8_ReleaseModelSet.cpp) =====
// 0x2D68E8 ReleaseModelSet (set): drops one reference (+0x6C); at 0 it frees each of the +4 0x60-byte models at +0 with 0x2A9C38,
// the array with 0x2B4B40, clears the count and hands set to the free hook at 0x7310D4; returns 1
#include "decomp_d.h"
namespace fn_002d68e8 {
PS2X_DECOMP(0x2D68E8, ReleaseModelSet, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t set64 = reg64(ctx, 4);
    const uint32_t set = static_cast<uint32_t>(set64);
    const uint32_t refs = g.ld32(set + 0x6C) - 1;
    g.st32(set + 0x6C, refs);
    if (refs != 0)
    {
        ret(ctx, 1);
        return;
    }
    for (uint32_t i = 0; i < g.ld32(set + 4); ++i)
        jal(rdram, ctx, runtime, 0x2A9C38u, {g.ld32(set) + i * 0x60});
    jal(rdram, ctx, runtime, 0x2B4B40u, {g.ld32(set)});
    g.st32(set + 4, 0);
    const uint32_t freeHook = g.ld32(0x730FC8u + 0x10C);
    setReg64(ctx, 4, set64);
    jal(rdram, ctx, runtime, freeHook);
    ret(ctx, 1);
}
} // namespace fn_002d68e8
