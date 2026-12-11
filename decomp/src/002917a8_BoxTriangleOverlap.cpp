// 0x2917A8 BoxTriangleOverlap(box, p0, p1, p2): 1 if the triangle p0 p1 p2 touches the box, else 0.
// box = { float max[3]; float min[3]; }. A leaf with a 0x100 byte stack frame (its scratch values only).
//   1. Outcodes: each corner gets bits for x > max.x (1), x < min.x (2), y (4, 8), z (0x10, 0x20).
//      A corner inside the box -> 1; all three outside one face -> 0.
//   2. Each edge whose two corners share no outside face is tested against the box faces it crosses (the
//      bits that differ). The test is the cross-multiplied form of "the point where the edge meets the face
//      plane lies inside that face" (no divide), with strict compares -> 1 on a hit.
//   3. Otherwise the box is tested against the triangle's plane (normal n = e1 x e2 from p0), then the box
//      diagonal that crosses that plane is tested against the triangle (both edges' sides) -> 1 or 0.
// f0 is left as the original leaves it (the last value it put there on the way out).
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a product can differ and move a compare that is right on the edge.

namespace
{
    using namespace ps2x_decomp_fpu;

    struct Vec3
    {
        float x, y, z;
        float operator[](int i) const { return i == 0 ? x : i == 1 ? y : z; }
    };

    Vec3 loadVec(const ps2x_decomp::Guest &g, uint32_t a) { return {g.ldf(a), g.ldf(a + 4), g.ldf(a + 8)}; }
    Vec3 subVec(const Vec3 &a, const Vec3 &b) { return {sub_s(a.x, b.x), sub_s(a.y, b.y), sub_s(a.z, b.z)}; }

    enum : uint32_t { kAboveX = 1, kBelowX = 2, kAboveY = 4, kBelowY = 8, kAboveZ = 0x10, kBelowZ = 0x20 };

    // Outcode of p. As the original reads the box, f0 ends as the min of the last axis where p <= max
    // (it is unchanged on an axis where p is above the max).
    uint32_t outcode(const Vec3 &max, const Vec3 &min, const Vec3 &p, float &f0)
    {
        uint32_t code = 0;
        if (!le_s(p.x, max.x))
            code |= kAboveX;
        else if (f0 = min.x, lt_s(p.x, min.x))
            code |= kBelowX;
        if (!le_s(p.y, max.y))
            code |= kAboveY;
        else if (f0 = min.y, lt_s(p.y, min.y))
            code |= kBelowY;
        if (!le_s(p.z, max.z))
            code |= kAboveZ;
        else if (f0 = min.z, lt_s(p.z, min.z))
            code |= kBelowZ;
        return code;
    }

    // Does the edge from a (direction d) cross face plane A (q = a[A] - plane value) inside the face?
    // B and C are the other two axes; toMax / toMin = a - box max / min. Each compare is the
    // "where the edge meets the plane" coordinate against that face's edges, multiplied through by d[A].
    // On a hit f0 is the last product, toMin[C] * d[A].
    bool crossesFace(int A, float q, const Vec3 &d, const Vec3 &toMax, const Vec3 &toMin, float &f0)
    {
        const int B = (A + 1) % 3, C = (A + 2) % 3;
        const float dA = d[A];
        float s = mul_s(q, d[B]);
        float t = mul_s(toMax[B], dA);
        if (lt_s(dA, 0.0f))
        {
            if (!lt_s(s, t) || (t = mul_s(toMin[B], dA), !lt_s(t, s)))
                return false;
            s = mul_s(q, d[C]);
            if (t = mul_s(toMax[C], dA), !lt_s(s, t))
                return false;
            f0 = t = mul_s(toMin[C], dA);
            return lt_s(t, s);
        }
        if (!lt_s(t, s) || (t = mul_s(toMin[B], dA), !lt_s(s, t)))
            return false;
        s = mul_s(q, d[C]);
        if (t = mul_s(toMax[C], dA), !lt_s(t, s))
            return false;
        f0 = t = mul_s(toMin[C], dA);
        return lt_s(s, t);
    }

    // Tests the edge a -> b against every face whose outside bit is set in faces (x max, x min, y max, ...).
    bool edgeHitsBox(const Vec3 &max, const Vec3 &min, const Vec3 &a, const Vec3 &b, uint32_t faces, float &f0)
    {
        const Vec3 d = subVec(b, a), toMin = subVec(a, min), toMax = subVec(a, max);
        for (int axis = 0; axis < 3; ++axis)
        {
            if ((faces & (1u << (axis * 2))) && crossesFace(axis, toMax[axis], d, toMax, toMin, f0))
                return true;
            if ((faces & (2u << (axis * 2))) && crossesFace(axis, toMin[axis], d, toMax, toMin, f0))
                return true;
        }
        return false;
    }

    bool sameSign(float a, float b) { return static_cast<int32_t>(std::bit_cast<uint32_t>(a) ^ std::bit_cast<uint32_t>(b)) >= 0; }
}

PS2X_DECOMP(0x2917A8, BoxTriangleOverlap, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t box = arg(ctx, 0);
    const Vec3 max = loadVec(g, box), min = loadVec(g, box + 0xC);
    const Vec3 p0 = loadVec(g, arg(ctx, 1)), p1 = loadVec(g, arg(ctx, 2)), p2 = loadVec(g, arg(ctx, 3));
    auto done = [&](float f0, uint32_t result) { ctx->f[0] = f0; ret(ctx, result); };

    // 1. corners
    float f0 = max.z;
    const uint32_t code0 = outcode(max, min, p0, f0);
    f0 = le_s(p0.z, max.z) ? min.z : max.z; // p0's test reloads max.z for the z axis
    if (code0 == 0)
        return done(f0, 1);
    f0 = max.x;
    const uint32_t code1 = outcode(max, min, p1, f0);
    if (code1 == 0)
        return done(f0, 1);
    const uint32_t code2 = outcode(max, min, p2, f0);
    if (code2 == 0)
        return done(f0, 1);
    if (code0 & code1 & code2)
        return done(f0, 0);

    // 2. edges
    if (!(code0 & code1) && edgeHitsBox(max, min, p0, p1, code0 ^ code1, f0))
        return done(f0, 1);
    if (!(code0 & code2) && edgeHitsBox(max, min, p0, p2, code0 ^ code2, f0))
        return done(f0, 1);
    if (!(code1 & code2) && edgeHitsBox(max, min, p1, p2, code1 ^ code2, f0))
        return done(f0, 1);

    // 3. the triangle's plane: the box corner c on the negative side of n (per axis), and the diagonal ext
    // from it to the opposite corner (x always starts at min.x; y / z start at min when n's sign matches n.x)
    const Vec3 e1 = subVec(p1, p0), e2 = subVec(p2, p0);
    const Vec3 n = {sub_s(mul_s(e1.y, e2.z), mul_s(e1.z, e2.y)), sub_s(mul_s(e1.z, e2.x), mul_s(e1.x, e2.z)),
                    sub_s(mul_s(e1.x, e2.y), mul_s(e1.y, e2.x))};
    const bool yFromMin = sameSign(n.x, n.y), zFromMin = sameSign(n.x, n.z);
    const float cy = yFromMin ? min.y : max.y, oy = yFromMin ? max.y : min.y;
    const float cz = zFromMin ? min.z : max.z, oz = zFromMin ? max.z : min.z;
    const Vec3 c = {sub_s(min.x, p0.x), sub_s(cy, p0.y), sub_s(cz, p0.z)}; // corner, from p0
    const Vec3 ext = {sub_s(max.x, min.x), sub_s(oy, cy), sub_s(oz, cz)};
    const float extN = add_s(add_s(mul_s(ext.x, n.x), mul_s(ext.y, n.y)), mul_s(ext.z, n.z));
    const float cornerN = add_s(add_s(mul_s(c.x, n.x), mul_s(c.y, n.y)), mul_s(c.z, n.z));
    const float lim = neg_s(extN);
    // the plane must lie between the corner and the opposite corner: strictly, on the side extN points
    const bool down = lt_s(lim, 0.0f);
    auto inside = [&](float v) { return down ? lt_s(v, 0.0f) && lt_s(lim, v) : lt_s(0.0f, v) && lt_s(v, lim); };
    if (!inside(cornerN))
        return done(extN, 0);
    // w = c x ext; the diagonal meets the plane inside the triangle when both edge terms and their sum are
    // inside (0, lim) the same way (barycentric coordinates times extN)
    const Vec3 w = {sub_s(mul_s(c.y, ext.z), mul_s(c.z, ext.y)), sub_s(mul_s(c.z, ext.x), mul_s(c.x, ext.z)),
                    sub_s(mul_s(c.x, ext.y), mul_s(c.y, ext.x))};
    const float e2z_wz = mul_s(e2.z, w.z);
    const float u = add_s(add_s(mul_s(e2.x, w.x), mul_s(e2.y, w.y)), e2z_wz);
    if (down ? !lt_s(u, 0.0f) : !lt_s(0.0f, u))
        return done(e2z_wz, 0);
    if (down ? !lt_s(lim, u) : !lt_s(u, lim))
        return done(e1.x, 0); // the original has already loaded e1.x (its branch delay slot)
    const float v = neg_s(add_s(add_s(mul_s(e1.x, w.x), mul_s(e1.y, w.y)), mul_s(e1.z, w.z)));
    if (down ? !lt_s(v, 0.0f) : !lt_s(0.0f, v))
        return done(v, 0);
    const float uv = add_s(u, v);
    return done(uv, (down ? lt_s(lim, uv) : lt_s(uv, lim)) ? 1 : 0);
}
