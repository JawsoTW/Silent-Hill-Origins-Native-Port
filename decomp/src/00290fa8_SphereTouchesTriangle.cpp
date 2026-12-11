// 0x290FA8 SphereTouchesTriangle(sphere, v0, v1, v2, normal, distance): 1 if the sphere {centre +0, radius +0xC}
// touches the triangle v0 v1 v2, else 0. With A, B, C the corners less the centre (on the stack at +0 / +0x10 /
// +0x20): 0 at once when on some axis all three lie beyond the radius on one side (sign bits of the floats, then the
// signs of A - r ... or A + r ...). Otherwise the triangle's unit normal ((v1 - v0) x (v2 - v0)) goes to normal (0 for
// a degenerate triangle), and it is 0 when the plane is more than the radius away (n . A outside [-r, r]); -(n . A)
// goes to *distance. Then 1 when a corner lies inside the sphere; 0 when the nearest corner P has P . Q above |P|^2
// for both other corners Q; and for each edge (A-B, B-C, C-A; X the closest point of its line to the centre) 0 when
// |X|^2 is above r^2 and the third corner lies beyond X's plane. Else 1.
// PS2RECOMP-QUIRK: c.lt.s / c.le.s, sub.s / add.s / mul.s / div.s / sqrt.s / neg.s as in the game (f0 at each exit).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x290FA8, SphereTouchesTriangle, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70);
    const uint32_t sphere = arg(ctx, 0), p0 = arg(ctx, 1), p1 = arg(ctx, 2), p2 = arg(ctx, 3);
    const uint32_t normal = arg(ctx, 4), distance = arg(ctx, 5);
    auto ldf = [&](uint32_t at) { return fbits(g.ld32(at)); };
    auto stf = [&](uint32_t at, float v) { g.st32(at, std::bit_cast<uint32_t>(v)); };
    auto bits = [](float v) { return static_cast<int32_t>(std::bit_cast<uint32_t>(v)); };
    float &f0 = ctx->f[0];
    struct Vec { float x, y, z; };
    auto load = [&](uint32_t at) { return Vec{ldf(at), ldf(at + 4u), ldf(at + 8u)}; };
    auto store = [&](uint32_t at, const Vec &v) {
        stf(at, v.x);
        stf(at + 4u, v.y);
        stf(at + 8u, v.z);
    };
    auto dot = [](const Vec &p, const Vec &q) { return add_s(add_s(mul_s(p.x, q.x), mul_s(p.y, q.y)), mul_s(p.z, q.z)); };

    // the corners less the centre: A (+0), B (+0x10), C (+0x20)
    const Vec centre = load(sphere);
    auto relative = [&](uint32_t p) {
        return Vec{sub_s(ldf(p), centre.x), sub_s(ldf(p + 4u), centre.y), sub_s(ldf(p + 8u), centre.z)};
    };
    const uint32_t aAt = stackFrame.at(0), bAt = stackFrame.at(0x10), cAt = stackFrame.at(0x20);
    const Vec a = relative(p0), b = relative(p1), c = relative(p2);
    store(aAt, a);
    store(bAt, b);
    store(cAt, c);
    f0 = c.z;

    // per axis: are all three corners beyond the radius on one side?
    for (uint32_t k = 0; k < 3u; ++k)
    {
        const float va = ldf(aAt + 4u * k), vb = ldf(bAt + 4u * k), vc = ldf(cAt + 4u * k);
        const int32_t signs = (bits(va) >> 31) + (bits(vb) >> 31) + (bits(vc) >> 31);
        if (signs == 0) // all at or above 0: all still so less the radius?
        {
            f0 = ldf(sphere + 0xCu);
            if ((bits(sub_s(va, f0)) | bits(sub_s(vb, f0)) | bits(sub_s(vc, f0))) >= 0)
                return ret(ctx, 0);
        }
        else if (signs == -3) // all below 0: all still so plus the radius?
        {
            f0 = ldf(sphere + 0xCu);
            if ((bits(add_s(va, f0)) & bits(add_s(vb, f0)) & bits(add_s(vc, f0))) < 0)
                return ret(ctx, 0);
        }
    }

    // the unit normal
    const Vec v0 = load(p0), v1 = load(p1), v2 = load(p2);
    const Vec edge1{sub_s(v1.x, v0.x), sub_s(v1.y, v0.y), sub_s(v1.z, v0.z)};
    const Vec edge2{sub_s(v2.x, v0.x), sub_s(v2.y, v0.y), sub_s(v2.z, v0.z)};
    store(stackFrame.at(0x50), edge1);
    store(stackFrame.at(0x60), edge2);
    Vec n{sub_s(mul_s(edge1.y, edge2.z), mul_s(edge1.z, edge2.y)),
          sub_s(mul_s(edge1.z, edge2.x), mul_s(edge1.x, edge2.z)),
          sub_s(mul_s(edge1.x, edge2.y), mul_s(edge1.y, edge2.x))};
    store(normal, n);
    f0 = add_s(add_s(mul_s(n.x, n.x), mul_s(n.y, n.y)), mul_s(n.z, n.z));
    if (le_s(f0, 0.0f))
        return ret(ctx, 0);
    const float length = sqrt_s(f0);
    const float scale = lt_s(0.0f, length) ? div_s(1.0f, length) : length;
    n = Vec{mul_s(ldf(normal), scale), mul_s(ldf(normal + 4u), scale), mul_s(ldf(normal + 8u), scale)};
    store(normal, n);
    f0 = n.x;

    // the plane's distance from the centre
    const float radius = ldf(sphere + 0xCu);
    f0 = dot(a, n);
    if (lt_s(f0, neg_s(radius)) || lt_s(radius, f0))
        return ret(ctx, 0);
    stf(distance, neg_s(f0));

    // a corner inside the sphere?
    auto squares = [](const Vec &v) { return add_s(mul_s(v.x, v.x), mul_s(v.y, v.y)); };
    f0 = ldf(sphere + 0xCu);
    const float radius2 = mul_s(f0, f0);
    const float a2 = add_s(squares(a), mul_s(a.z, a.z));
    stf(stackFrame.at(0x40), a2);
    if (le_s(a2, radius2))
        return ret(ctx, 1);
    f0 = squares(b);
    const float b2 = add_s(f0, mul_s(b.z, b.z));
    stf(stackFrame.at(0x44), b2);
    if (le_s(b2, radius2))
        return ret(ctx, 1);
    f0 = squares(c);
    const float c2 = add_s(f0, mul_s(c.z, c.z));
    stf(stackFrame.at(0x48), c2);
    if (le_s(c2, radius2))
        return ret(ctx, 1);

    // the nearest corner P: is all of the triangle beyond the plane through it?
    auto beyond = [&](const Vec &p, float p2, const Vec &q, const Vec &r) {
        f0 = dot(p, q);
        if (!lt_s(p2, f0))
            return false;
        f0 = dot(p, r);
        return lt_s(p2, f0);
    };
    bool away;
    if (lt_s(a2, b2))
        away = lt_s(c2, a2) ? beyond(c, c2, a, b) : beyond(a, a2, b, c);
    else
        away = lt_s(c2, b2) ? beyond(c, c2, a, b) : beyond(b, b2, a, c);
    if (away)
        return ret(ctx, 0);

    // each edge's line: its closest point X to the centre; is the third corner beyond X's plane?
    auto edgeAway = [&](const Vec &p, const Vec &q, const Vec &r) {
        const Vec e{sub_s(q.x, p.x), sub_s(q.y, p.y), sub_s(q.z, p.z)};
        store(stackFrame.at(0x30), e);
        const float t = div_s(add_s(add_s(mul_s(e.x, p.x), mul_s(e.y, p.y)), mul_s(e.z, p.z)),
                              add_s(add_s(mul_s(e.x, e.x), mul_s(e.y, e.y)), mul_s(e.z, e.z)));
        const Vec x{sub_s(p.x, mul_s(e.x, t)), sub_s(p.y, mul_s(e.y, t)), sub_s(p.z, mul_s(e.z, t))};
        store(stackFrame.at(0x40), x);
        f0 = squares(x);
        const float x2 = add_s(f0, mul_s(x.z, x.z));
        if (!lt_s(radius2, x2))
            return false;
        f0 = dot(x, r);
        return lt_s(x2, f0);
    };
    if (edgeAway(a, b, c) || edgeAway(b, c, a) || edgeAway(c, a, b))
        return ret(ctx, 0);
    return ret(ctx, 1);
}
