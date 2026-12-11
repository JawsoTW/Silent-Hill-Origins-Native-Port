// 0x2A7428 SweepBox_2A7428(box, from, to, hit): moves a sphere (radius box +0x4C) from `from` toward `to` against
// an axis-aligned box centred on the origin (half extents box +0x40 / +0x44 / +0x48), walking the box's features:
// each axis is classed by where the position is (-1 below, +1 above, 0 inside the slab), and the count of inside
// axes picks the feature:
//   0  a corner: the sphere around it (IntersectRaySphere_2AA9B8), or one of the three faces next to it
//      (IntersectRayPlane_2AA858) the motion goes in through, whichever comes first;
//   1  an edge along the inside axis: the cylinder around it (IntersectRayCylinder_2AA350, axis from the unit
//      table at 0x6AE348), the planes that end the edge or the faces next to it;
//   2  a face: the face plane moved out by the radius, or the side planes that leave it;
//   3  inside the box: the normal is the nearest face's.
// Moving to a plane changes the class and goes on, up to six times. hit = {+0 box, +4 position, +0x10 normal,
// +0x1C t (summed over the steps)}; returns 1 on a hit (position and normal written), else 0. The ray tests'
// answers (+0 / +4) are the numerator and denominator of the step fraction; two are compared by cross products.
// Every vector the game keeps on the stack is kept at the same stack offsets here (the ray tests take pointers to
// them), and the registers it leaves are kept as the game leaves them.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x2A7428, SweepBox_2A7428, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    enum { V1 = 3, A0 = 4, A1 = 5, A2 = 6, A3 = 7, T0 = 8, T1 = 9, T2 = 10, T3 = 11, T4 = 12, T5 = 13, T6 = 14 };
    float *const f = ctx->f;
    const auto R = [&](int r, uint32_t v) { setReg(ctx, r, v); };
    const uint32_t box = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2), hit = arg(ctx, 3);
    const Frame frame(ctx, 0x1C0);
    const auto sp = [&](uint32_t off) { return frame.at(off); };
    const auto ld = [&](uint32_t at) { return g.ldf(at); };
    const auto st = [&](uint32_t at, float v) { g.stf(at, v); };
    const auto copy12 = [&](uint32_t dst, uint32_t src, int lo64, int hi32) { // ldl/ldr + lw, sdl/sdr + sw
        const uint64_t xy = g.ldu64(src);
        const uint32_t z = g.ld32(src + 8u);
        setReg64(ctx, lo64, xy);
        setReg(ctx, hi32, z);
        g.stu64(dst, xy);
        g.st32(dst + 8u, z);
    };
    const auto copy8 = [&](uint32_t dst, uint32_t src, int r) { // ldl/ldr, sdl/sdr
        const uint64_t v = g.ldu64(src);
        setReg64(ctx, r, v);
        g.stu64(dst, v);
    };
    // PS2RECOMP-QUIRK: float math (add.s, sub.s, mul.s, div.s, neg.s and the compares) goes through the PS2 float
    // helpers, a div.s by 0 included; bltz / blez on the ray tests' answers test the low word only (the EE tests
    // all 64 bits)
    const auto answer = [&] { return static_cast<int32_t>(reg(ctx, 2)); };
    // the stack: the position, `to`, the motion, the half extents, the motion's sign and the position's class per
    // axis, the normal, the best answer so far, the corner, and the answers being tried
    const uint32_t pos = sp(0u), toCopy = sp(0x10u), delta = sp(0x20u), half = sp(0x30u), sign = sp(0x40u);
    const uint32_t region = sp(0x50u), normal = sp(0x60u), best = sp(0x70u), corner = sp(0x80u);
    const uint32_t tryFace = sp(0x90u), edgeBest = sp(0xA0u), tryEdge = sp(0xB0u), trySide = sp(0xC0u);
    const uint32_t itersAt = sp(0xD4u);

    R(T2, 0u);
    int32_t lastInside = 0; // s6: the one inside axis, or (with two) the one outside axis
    g.st32(sp(0xD0u), hit);
    const float radius = ld(box + 0x4Cu);
    float faceSign = 1.0f; // f23
    R(A3, 0u);
    uint32_t inside = 0;
    f[2] = ld(box + 0x40u);
    f[0] = ld(box + 0x44u);
    f[1] = ld(box + 0x48u);
    copy12(pos, from, V1, T0);
    R(V1, 6u);
    f[6] = ld(0x6B3A28u); // the "nearest face" distance to beat
    g.st32(itersAt, 6u);
    copy12(toCopy, to, A1, T0);
    st(half, f[2]);
    st(half + 4u, f[0]);
    st(half + 8u, f[1]);
    f[0] = ld(toCopy);
    f[4] = ld(pos);
    f[1] = ld(toCopy + 4u);
    f[5] = sub_s(f[0], f[4]);
    f[2] = ld(pos + 4u);
    f[0] = ld(toCopy + 8u);
    f[3] = ld(pos + 8u);
    f[1] = sub_s(f[1], f[2]);
    st(delta, f[5]);
    f[0] = sub_s(f[0], f[3]);
    st(delta + 4u, f[1]);
    st(delta + 8u, f[0]);
    f[7] = 0.0f;
    f[9] = faceSign;
    f[8] = -1.0f;
    R(T6, 1u);
    R(T5, 2u);
    R(T4, 3u);

    // class each axis; remember the face the position is furthest outside of (or least inside)
    const auto classify = [&](uint32_t k, float d, int p) {
        const uint32_t o = 4u * k;
        if (!le_s(f[7], d))
            f[0] = -1.0f;
        else if (!lt_s(f[7], d))
            f[0] = 0.0f;
        else
            f[0] = 1.0f;
        st(sign + o, f[0]);
        f[1] = ld(half + o);
        f[2] = neg_s(f[1]);
        f[0] = sub_s(f[2], f[p]);
        if (lt_s(f[6], f[0]))
        {
            faceSign = -1.0f;
            f[6] = f[0];
            R(T2, k);
        }
        f[0] = sub_s(f[p], f[1]);
        if (lt_s(f[6], f[0]))
        {
            faceSign = 1.0f;
            f[6] = f[0];
            R(T2, k);
        }
        f[0] = ld(pos + o);
        if (lt_s(f[0], f[2]))
            st(region + o, f[8]);
        else if (lt_s(f[1], f[0]))
            st(region + o, f[9]);
        else
        {
            ++inside;
            R(A3, inside);
            if (inside == 1u)
                lastInside = static_cast<int32_t>(k);
            else if (inside == 2u)
                lastInside = 3 - (static_cast<int32_t>(k) + lastInside);
            g.st32(region + o, 0u);
        }
    };
    classify(0u, f[5], 4);
    for (uint32_t k = 1; k < 3u; ++k)
    {
        f[0] = ld(delta + 4u * k);
        f[3] = ld(pos + 4u * k);
        classify(k, f[0], 3);
    }
    R(A1, sp(0xCu));
    R(A2, sp(0xCu));
    R(T0, sp(0x3Cu));
    R(T1, sp(0x4Cu));
    R(T3, sp(0x34u));

    R(A1, hit);
    R(A2, normal);
    g.st32(hit + 0x1Cu, 0u);
    g.st32(hit, box);
    g.st32(sp(0xDCu), sp(4u * static_cast<uint32_t>(reg(ctx, T2)))); // the nearest face's axis
    const float one = 1.0f; // f24
    const float zero = ld(hit + 0x1Cu); // f22: 0
    g.st32(sp(0xD8u), normal);

    enum { Advance, Normalize, Done } next;
    for (;;)
    {
        if ((inside & 2u) == 0u)
        {
            // the corner of the box's features: half extents times the class
            f[3] = ld(half);
            f[1] = ld(region);
            f[2] = ld(region + 4u);
            f[1] = mul_s(f[1], f[3]);
            f[4] = ld(half + 4u);
            f[0] = ld(region + 8u);
            f[3] = ld(half + 8u);
            f[2] = mul_s(f[2], f[4]);
            st(corner, f[1]);
            f[0] = mul_s(f[0], f[3]);
            st(corner + 4u, f[2]);
            st(corner + 8u, f[0]);
            if (inside == 0u)
            {
                // a corner: its sphere
                R(A2, delta);
                R(A0, best);
                R(A1, pos);
                R(A3, corner);
                f[12] = radius;
                call(rdram, ctx, runtime, 0x2AA9B8u, {}); // IntersectRaySphere(best, pos, delta, corner)
                int32_t found = answer();
                R(A2, corner);
                if (found < 0)
                    return ret(ctx, 0u);
                f[1] = 0.0f;
                if (le_s(radius, f[1]))
                    found = 0;
                f[0] = ld(best);
                if (found > 0)
                {
                    const bool touching = eq_s(f[0], f[1]);
                    f[3] = ld(corner);
                    if (touching)
                    {
                        // already touching: the normal is from the corner
                        f[1] = ld(pos);
                        f[2] = ld(pos + 4u);
                        f[1] = sub_s(f[1], f[3]);
                        f[4] = ld(corner + 4u);
                        f[0] = ld(pos + 8u);
                        f[3] = ld(corner + 8u);
                        f[2] = sub_s(f[2], f[4]);
                        st(normal, f[1]);
                        f[0] = sub_s(f[0], f[3]);
                        st(normal + 4u, f[2]);
                        st(normal + 8u, f[0]);
                        f[12] = 1.0f;
                        R(A0, g.ld32(sp(0xD8u)));
                        next = Normalize;
                        goto out;
                    }
                }
                // the faces next to the corner that the motion goes in through
                R(A3, g.ld32(sp(0xE0u)));
                int32_t face = -1;
                const float zeroF = 0.0f; // f20
                for (uint32_t k = 0; k < 3u; ++k)
                {
                    const uint32_t o = 4u * k;
                    if (k == 0u)
                    {
                        f[12] = ld(region);
                        f[0] = ld(sign);
                    }
                    else
                    {
                        if (k == 1u)
                            f[0] = ld(sign + 4u);
                        // (for k == 2, f0 already holds sign[2])
                        f[12] = ld(region + o);
                    }
                    f[0] = mul_s(f[0], f[12]);
                    if (k == 1u)
                        R(A0, tryFace);
                    if (k == 2u)
                        R(A3, 2u);
                    if (lt_s(f[0], zeroF))
                    {
                        f[13] = ld(half + o);
                        R(A0, tryFace);
                        R(A1, pos);
                        R(A2, delta);
                        R(A3, k);
                        call(rdram, ctx, runtime, 0x2AA858u, {}); // IntersectRayPlane(try, pos, delta, k, side, half)
                        const int32_t v = answer();
                        if (v > 0)
                        {
                            f[1] = ld(best);
                            bool take = true;
                            if (found > 0)
                            {
                                f[3] = ld(tryFace + 4u);
                                f[0] = ld(tryFace);
                                f[2] = ld(best + 4u);
                                f[1] = mul_s(f[1], f[3]);
                                f[0] = mul_s(f[0], f[2]);
                                take = le_s(f[0], f[1]);
                            }
                            if (take)
                            {
                                copy8(best, tryFace, k == 1u ? A0 : T0);
                                found = v;
                                face = static_cast<int32_t>(k);
                            }
                        }
                    }
                    if (k == 1u)
                        f[0] = ld(sign + 8u);
                }
                if (found <= 0)
                    return ret(ctx, 0u);
                if (face >= 0)
                {
                    // a face first: the class becomes an edge (inside on that axis)
                    R(A3, 1u);
                    inside = 1u;
                    g.st32(region + 4u * static_cast<uint32_t>(face), 0u);
                    lastInside = face;
                    next = Advance;
                    goto out;
                }
                // the sphere first: move there, normal = (position - corner) / radius
                f[2] = ld(best);
                f[1] = ld(best + 4u);
                R(A0, hit);
                f[6] = div_s(f[2], f[1]);
                f[0] = add_s(ld(hit + 0x1Cu), f[6]);
                st(hit + 0x1Cu, f[0]);
                f[2] = mul_s(ld(delta), f[6]);
                f[5] = mul_s(ld(delta + 4u), f[6]);
                f[0] = mul_s(ld(delta + 8u), f[6]);
                f[4] = add_s(ld(pos), f[2]);
                f[3] = add_s(ld(pos + 4u), f[5]);
                f[1] = add_s(ld(pos + 8u), f[0]);
                st(pos, f[4]);
                st(pos + 4u, f[3]);
                st(pos + 8u, f[1]);
                f[0] = ld(corner);
                f[5] = ld(corner + 4u);
                f[4] = sub_s(f[4], f[0]);
                f[2] = ld(corner + 8u);
                f[3] = sub_s(f[3], f[5]);
                f[1] = sub_s(f[1], f[2]);
                f[0] = div_s(one, radius);
                f[1] = mul_s(f[1], f[0]);
                f[4] = mul_s(f[4], f[0]);
                f[3] = mul_s(f[3], f[0]);
                st(normal + 8u, f[1]);
                st(normal, f[4]);
                st(normal + 4u, f[3]);
                next = Done;
                goto out;
            }

            // an edge along axis lastInside: its cylinder
            const uint32_t edge = static_cast<uint32_t>(lastInside);
            R(A0, best);
            R(A1, pos);
            ctx->lo = 0x6AE348u; // mtlo: the unit axes
            R(A2, delta);
            R(A3, corner);
            uint32_t axisAt;
            { // madd s0, s6, 12
                const int64_t acc = static_cast<int64_t>(((ctx->hi & 0xFFFFFFFFull) << 32) | (ctx->lo & 0xFFFFFFFFull)) +
                                    static_cast<int64_t>(lastInside) * 12;
                ctx->lo = sext(static_cast<uint32_t>(acc));
                ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(acc) >> 32));
                axisAt = static_cast<uint32_t>(acc);
            }
            f[12] = radius;
            R(T1, 0u);
            R(T2, 0u);
            int32_t edgeBestAxis = lastInside; // s2
            R(T0, axisAt);
            call(rdram, ctx, runtime, 0x2AA350u, {}); // IntersectRayCylinder(best, pos, delta, corner, axis, r, 0, 0)
            int32_t found = answer();
            if (found < 0)
                return ret(ctx, 0u);
            f[5] = 0.0f;
            if (le_s(radius, f[5]))
                found = 0;
            f[0] = ld(best);
            if (found > 0)
            {
                const bool touching = eq_s(f[0], f[5]);
                f[3] = ld(corner);
                if (touching)
                {
                    // already touching: the normal is the offset from the edge
                    f[1] = ld(pos);
                    f[2] = ld(pos + 4u);
                    f[1] = sub_s(f[1], f[3]);
                    f[4] = ld(corner + 4u);
                    f[0] = ld(pos + 8u);
                    f[3] = ld(corner + 8u);
                    f[2] = sub_s(f[2], f[4]);
                    st(normal, f[1]);
                    f[0] = sub_s(f[0], f[3]);
                    st(normal + 4u, f[2]);
                    st(normal + 8u, f[0]);
                    R(A0, g.ld32(sp(0xD8u)));
                    st(normal + 4u * edge, f[5]);
                    R(A2, axisAt);
                    f[12] = zero;
                    next = Normalize;
                    goto out;
                }
            }
            // the plane that ends the edge in the motion's direction along it
            const uint32_t eo = 4u * edge;
            f[2] = -1.0f;
            f[0] = ld(delta + eo);
            if (lt_s(zero, f[0]))
                f[2] = 1.0f;
            f[0] = ld(pos + eo);
            int32_t edgeFound = 1; // s4
            R(A0, g.ld32(sp(0xE4u)));
            f[0] = mul_s(f[2], f[0]);
            f[1] = ld(half + eo);
            f[1] = sub_s(f[1], f[0]);
            st(edgeBest, f[1]);
            f[0] = ld(delta + eo);
            f[0] = mul_s(f[2], f[0]);
            const bool reaches = le_s(f[1], f[0]);
            st(edgeBest + 4u, f[0]);
            if (!reaches)
                edgeFound = 0;
            // the faces next to the edge (the other two axes, in turn)
            R(A1, 1u);
            uint32_t k = (1u << edge) & 3u;
            R(A2, sign);
            if (k != edge)
            {
                const float zeroF = 0.0f; // f20
                do
                {
                    const uint32_t o = 4u * k;
                    R(A0, o);
                    f[12] = ld(region + o);
                    f[0] = ld(sign + o);
                    f[0] = mul_s(f[0], f[12]);
                    R(A1, pos);
                    if (lt_s(f[0], zeroF))
                    {
                        R(A3, half);
                        R(A2, delta);
                        f[13] = ld(half + o);
                        R(A0, tryEdge);
                        R(A3, k);
                        call(rdram, ctx, runtime, 0x2AA858u, {}); // IntersectRayPlane(try, pos, delta, k, side, half)
                        const int32_t v = answer();
                        if (v > 0)
                        {
                            f[1] = ld(edgeBest);
                            bool take = true;
                            if (edgeFound > 0)
                            {
                                f[3] = ld(tryEdge + 4u);
                                f[0] = ld(tryEdge);
                                f[2] = ld(edgeBest + 4u);
                                f[1] = mul_s(f[1], f[3]);
                                f[0] = mul_s(f[0], f[2]);
                                take = le_s(f[0], f[1]);
                            }
                            if (take)
                            {
                                copy8(edgeBest, tryEdge, T0);
                                edgeFound = v;
                                edgeBestAxis = static_cast<int32_t>(k);
                            }
                        }
                    }
                    k = (1u << k) & 3u;
                    R(A2, sign);
                } while (k != edge);
            }
            f[3] = ld(best);
            if (found > 0)
            {
                f[2] = ld(best + 4u);
                bool cylinderFirst = true;
                if (edgeFound > 0)
                {
                    f[1] = ld(edgeBest);
                    f[0] = ld(edgeBest + 4u);
                    f[1] = mul_s(f[1], f[2]);
                    f[0] = mul_s(f[3], f[0]);
                    cylinderFirst = le_s(f[0], f[1]);
                }
                if (cylinderFirst)
                {
                    // the cylinder first: move there, normal = offset from the edge / radius
                    f[6] = div_s(f[3], f[2]);
                    R(A0, hit);
                    f[0] = add_s(ld(hit + 0x1Cu), f[6]);
                    st(hit + 0x1Cu, f[0]);
                    f[1] = mul_s(ld(delta), f[6]);
                    f[5] = mul_s(ld(delta + 4u), f[6]);
                    f[0] = mul_s(ld(delta + 8u), f[6]);
                    f[4] = add_s(ld(pos), f[1]);
                    f[2] = add_s(ld(pos + 4u), f[5]);
                    f[3] = add_s(ld(pos + 8u), f[0]);
                    st(pos, f[4]);
                    st(pos + 4u, f[2]);
                    st(pos + 8u, f[3]);
                    f[0] = ld(corner);
                    f[5] = ld(corner + 4u);
                    f[4] = sub_s(f[4], f[0]);
                    f[1] = ld(corner + 8u);
                    f[2] = sub_s(f[2], f[5]);
                    f[3] = sub_s(f[3], f[1]);
                    st(normal, f[4]);
                    st(normal + 4u, f[2]);
                    st(normal + 8u, f[3]);
                    g.st32(normal + eo, 0u);
                    f[0] = div_s(one, radius);
                    f[1] = mul_s(ld(normal), f[0]);
                    f[2] = mul_s(ld(normal + 4u), f[0]);
                    f[3] = mul_s(ld(normal + 8u), f[0]);
                    st(normal, f[1]);
                    st(normal + 4u, f[2]);
                    st(normal + 8u, f[3]);
                    next = Done;
                    goto out;
                }
            }
            if (edgeFound <= 0)
                return ret(ctx, 0u);
            if (edgeBestAxis == lastInside)
            {
                // the edge's end: a corner next
                R(A1, sign);
                R(A3, 0u);
                inside = 0u;
                st(region + eo, ld(sign + eo));
            }
            else
            {
                // a face next to the edge: inside on two axes, lastInside the outside one
                const uint32_t faceAxis = static_cast<uint32_t>(edgeBestAxis);
                R(A2, 3u);
                g.st32(region + 4u * faceAxis, 0u);
                lastInside = 3 - (edgeBestAxis + lastInside);
                R(A3, 2u);
                inside = 2u;
            }
            copy8(best, edgeBest, T0);
            next = Advance;
            goto out;
        }

        R(T0, g.ld32(sp(0xDCu)));
        if (inside != 2u)
        {
            // inside the box: the nearest face's normal
            st(normal, zero);
            st(normal + 8u, zero);
            st(normal + 4u, zero);
            st(g.ld32(sp(0xDCu)) + 0x60u, faceSign);
            next = Done;
            goto out;
        }
        {
            // a face (outside on axis lastInside): its plane moved out by the radius
            const uint32_t axis = static_cast<uint32_t>(lastInside);
            const uint32_t o = 4u * axis;
            R(A1, half);
            R(A0, best);
            f[12] = ld(region + o);
            f[13] = ld(half + o);
            R(A1, pos);
            R(A2, delta);
            R(A3, axis);
            f[13] = add_s(f[13], radius);
            int32_t bestAxis = lastInside; // s2
            call(rdram, ctx, runtime, 0x2AA858u, {}); // IntersectRayPlane(best, pos, delta, axis, side, half + r)
            int32_t found = answer();
            if (found < 0)
                return ret(ctx, 0u);
            f[0] = ld(best);
            if (found > 0 && eq_s(f[0], zero))
            {
                // already touching: the face's normal
                g.st32(normal + 8u, 0u);
                g.st32(normal + 4u, 0u);
                g.st32(normal, 0u);
                f[0] = ld(region + o);
                st(normal + o, f[0]);
                next = Done;
                goto out;
            }
            // the side planes that leave the face (the other two axes, in turn)
            R(A2, 1u);
            uint32_t k = (1u << axis) & 3u;
            R(A3, sign);
            if (k != axis)
            {
                const float zeroF = 0.0f; // f20
                do
                {
                    const uint32_t ko = 4u * k;
                    f[12] = ld(sign + ko);
                    if (!eq_s(f[12], zeroF))
                    {
                        R(T0, half);
                        f[12] = neg_s(f[12]);
                        R(A0, trySide);
                        R(A1, pos);
                        R(A2, delta);
                        f[13] = ld(half + ko);
                        R(A3, k);
                        f[13] = neg_s(f[13]);
                        call(rdram, ctx, runtime, 0x2AA858u, {}); // IntersectRayPlane(try, pos, delta, k, -sign, -half)
                        const int32_t v = answer();
                        f[1] = ld(trySide);
                        if (v > 0)
                        {
                            f[3] = ld(best + 4u);
                            f[0] = ld(best);
                            f[2] = ld(trySide + 4u);
                            f[1] = mul_s(f[1], f[3]);
                            f[0] = mul_s(f[0], f[2]);
                            if (lt_s(f[1], f[0]))
                            {
                                copy8(best, trySide, T1);
                                found = v;
                                bestAxis = static_cast<int32_t>(k);
                            }
                        }
                    }
                    k = (1u << k) & 3u;
                    R(A3, sign);
                } while (k != axis);
            }
            if (found <= 0)
                return ret(ctx, 0u);
            R(A2, sign);
            if (bestAxis == lastInside)
            {
                // the face itself: move there, the face's normal
                st(normal, zero);
                st(normal + 8u, zero);
                st(normal + 4u, zero);
                R(A1, hit);
                f[0] = ld(region + o);
                f[2] = ld(hit + 0x1Cu);
                st(normal + o, f[0]);
                f[1] = ld(best);
                f[0] = ld(best + 4u);
                f[6] = div_s(f[1], f[0]);
                f[2] = add_s(f[2], f[6]);
                st(hit + 0x1Cu, f[2]);
                f[4] = mul_s(ld(delta), f[6]);
                f[5] = mul_s(ld(delta + 4u), f[6]);
                f[3] = mul_s(ld(delta + 8u), f[6]);
                f[2] = add_s(ld(pos), f[4]);
                f[0] = add_s(ld(pos + 4u), f[5]);
                f[1] = add_s(ld(pos + 8u), f[3]);
                st(pos, f[2]);
                st(pos + 4u, f[0]);
                st(pos + 8u, f[1]);
                next = Done;
                goto out;
            }
            // over a side: an edge next (inside on the face axis, now on the side axis's edge)
            const uint32_t side = static_cast<uint32_t>(bestAxis);
            R(A3, 3u);
            R(A0, side + axis);
            lastInside = 3 - (bestAxis + lastInside);
            f[0] = ld(sign + 4u * side);
            R(A3, 1u);
            inside = 1u;
            st(region + 4u * side, f[0]);
            next = Advance;
        }
    out:
        if (next != Advance)
            break;
        // move by the best fraction and go on toward `to`
        f[2] = ld(best);
        f[1] = ld(best + 4u);
        R(T1, hit);
        f[6] = div_s(f[2], f[1]);
        f[0] = add_s(ld(hit + 0x1Cu), f[6]);
        st(hit + 0x1Cu, f[0]);
        f[1] = mul_s(ld(delta), f[6]);
        f[2] = mul_s(ld(delta + 4u), f[6]);
        f[0] = mul_s(ld(delta + 8u), f[6]);
        f[3] = add_s(ld(pos), f[1]);
        f[4] = add_s(ld(pos + 4u), f[2]);
        f[5] = add_s(ld(pos + 8u), f[0]);
        st(pos, f[3]);
        st(pos + 4u, f[4]);
        st(pos + 8u, f[5]);
        f[1] = sub_s(ld(toCopy), f[3]);
        f[2] = sub_s(ld(toCopy + 4u), f[4]);
        f[0] = sub_s(ld(toCopy + 8u), f[5]);
        st(delta, f[1]);
        st(delta + 4u, f[2]);
        st(delta + 8u, f[0]);
        const uint32_t left = g.ld32(itersAt) - 1u;
        R(T3, left);
        g.st32(itersAt, left);
        if (left == 0u)
            return ret(ctx, 0u);
    }
    if (next == Normalize)
    {
        R(A1, static_cast<uint32_t>(reg(ctx, A0)));
        call(rdram, ctx, runtime, 0x2AA760u, {}); // NormalizeOrScale(normal, normal, a2)
    }
    // the hit: position and normal out
    copy12(hit + 4u, pos, V1, A0);
    R(A3, hit);
    copy12(hit + 0x10u, normal, T0, T1);
    ret(ctx, 1u);
}
