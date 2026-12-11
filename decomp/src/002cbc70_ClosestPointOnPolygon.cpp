// 0x2CBC70 ClosestPointOnPolygon(verts, count, normal, point, out, edgeOut): finds where point lands on the polygon
// (count vertices, stride 0x10, normal n). For each edge i (vertex i to the next, the last one wrapping to 0) with
// e = v[i+1] - v[i] and w = point - v[i], s = e . (n x w) is how far outside that edge the point is (s >= 0); the
// edge with the largest s^2 / |e|^2 (compared as s^2 * bestLen > bestS^2 * len, starting from -FLT_MAX (0x6B3B5C)
// and 1) is written to *edgeOut (count when there is none; *edgeOut = count first). With no such edge the point is
// dropped onto the plane through v[0]: out = point + n * ((v[0] - point) . n), and the result is 2. Otherwise
// out = the point on that edge nearest point (t = (e . w) / |e|^2: v[i] when t <= 0, v[i+1] when |e|^2 <= t, both
// giving 0; else 1). Each dot is (x0*y0 + x1*y1) + x2*y2; n, point and the vertices are read again for each out
// component, as the game does.
// 0x40-byte frame: e +0, the last loop's w +0x10, v[0] - point +0x20, w +0x30 (no calls, no ra).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2CBC70, ClosestPointOnPolygon, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t verts = reg(ctx, 4), count = reg(ctx, 5), normal = reg(ctx, 6), point = reg(ctx, 7);
    const uint32_t out = reg(ctx, 8), edgeOut = reg(ctx, 9);
    Frame f(ctx, 0x40);
    const uint32_t sp = f.at(0);
    const auto dot = [](float x0, float y0, float x1, float y1, float x2, float y2) {
        return add_s(add_s(mul_s(x0, y0), mul_s(x1, y1)), mul_s(x2, y2));
    };
    const auto next = [&](uint32_t i) { return static_cast<int32_t>(i - (count - 1u)) < 0 ? i + 1u : 0u; };
    const auto vtx = [&](uint32_t i, uint32_t c) { return g.ldf(verts + i * 0x10u + c * 4u); };

    float bestS2 = g.ldf(0x6B3B5Cu), bestLen = 1.0f;
    g.st32(edgeOut, count);
    if (count != 0)
    {
        const float px = g.ldf(point), py = g.ldf(point + 4u), pz = g.ldf(point + 8u);
        const float n1 = g.ldf(normal + 4u), n2 = g.ldf(normal + 8u), n0 = g.ldf(normal);
        float e[3] = {}, w[3] = {};
        for (uint32_t i = 0; i < count; ++i)
        {
            const uint32_t j = next(i);
            e[2] = sub_s(vtx(j, 2), vtx(i, 2));
            e[0] = sub_s(vtx(j, 0), vtx(i, 0));
            e[1] = sub_s(vtx(j, 1), vtx(i, 1));
            w[0] = sub_s(px, vtx(i, 0));
            w[1] = sub_s(py, vtx(i, 1));
            w[2] = sub_s(pz, vtx(i, 2));
            const float c0 = sub_s(mul_s(n1, w[2]), mul_s(n2, w[1]));
            const float c1 = sub_s(mul_s(n2, w[0]), mul_s(n0, w[2]));
            const float c2 = sub_s(mul_s(n0, w[1]), mul_s(n1, w[0]));
            const float s = add_s(add_s(mul_s(e[0], c0), mul_s(e[1], c1)), mul_s(e[2], c2));
            if (!le_s(0.0f, s))
                continue;
            const float s2 = mul_s(s, s);
            const float len = add_s(add_s(mul_s(e[0], e[0]), mul_s(e[1], e[1])), mul_s(e[2], e[2]));
            if (lt_s(mul_s(bestS2, len), mul_s(s2, bestLen)))
            {
                g.st32(edgeOut, i);
                bestS2 = s2;
                bestLen = len;
            }
        }
        g.stf(sp + 0x18u, w[2]);
        g.stf(sp + 0x14u, w[1]);
        g.stf(sp + 0x10u, w[0]);
        g.stf(sp + 8u, e[2]);
        g.stf(sp + 4u, e[1]);
        g.stf(sp, e[0]);
    }
    const uint32_t edge = g.ld32(edgeOut);
    if (edge == count)
    {
        const float dx = sub_s(g.ldf(verts), g.ldf(point)); // v[0] - point, read in the game's order
        const float dy = sub_s(g.ldf(verts + 4u), g.ldf(point + 4u));
        const float dz = sub_s(g.ldf(verts + 8u), g.ldf(point + 8u));
        g.stf(sp + 0x24u, dy);
        g.stf(sp + 0x28u, dz);
        g.stf(sp + 0x20u, dx);
        const auto d = [&]() {
            return dot(dx, g.ldf(normal), dy, g.ldf(normal + 4u), dz, g.ldf(normal + 8u));
        };
        float dd = d();
        g.stf(out, add_s(g.ldf(point), mul_s(g.ldf(normal), dd)));
        dd = d();
        g.stf(out + 4u, add_s(g.ldf(point + 4u), mul_s(g.ldf(normal + 4u), dd)));
        dd = d();
        const float z = mul_s(g.ldf(normal + 8u), dd);
        g.stf(out + 8u, add_s(g.ldf(point + 8u), z));
        ctx->f[0] = z;
        setReg(ctx, 2, 2);
        return retVoid(ctx);
    }
    const uint32_t j = next(edge);
    const uint32_t a = verts + edge * 0x10u;
    const float ex = sub_s(vtx(j, 0), g.ldf(a)), ey = sub_s(vtx(j, 1), g.ldf(a + 4u)), ez = sub_s(vtx(j, 2), g.ldf(a + 8u));
    g.stf(sp, ex);
    g.stf(sp + 4u, ey);
    g.stf(sp + 8u, ez);
    const float len = add_s(add_s(mul_s(ex, ex), mul_s(ey, ey)), mul_s(ez, ez));
    const float wx = sub_s(g.ldf(point), g.ldf(a)), wz = sub_s(g.ldf(point + 8u), g.ldf(a + 8u));
    const float wy = sub_s(g.ldf(point + 4u), g.ldf(a + 4u));
    g.stf(sp + 0x30u, wx);
    g.stf(sp + 0x38u, wz);
    g.stf(sp + 0x34u, wy);
    const float t = dot(ex, wx, ey, wy, ez, wz);
    float k;
    uint32_t result = 0;
    if (le_s(t, 0.0f))
        k = 0.0f;
    else if (le_s(len, t))
        k = 1.0f;
    else
    {
        k = div_s(t, len);
        result = 1;
    }
    const float mx = mul_s(g.ldf(sp), k), my = mul_s(g.ldf(sp + 4u), k), mz = mul_s(g.ldf(sp + 8u), k);
    g.stf(out, add_s(g.ldf(a), mx));
    const float y = add_s(g.ldf(a + 4u), my);
    g.stf(out + 4u, y);
    g.stf(out + 8u, add_s(g.ldf(a + 8u), mz));
    ctx->f[0] = y;
    setReg(ctx, 2, result);
    retVoid(ctx);
}
