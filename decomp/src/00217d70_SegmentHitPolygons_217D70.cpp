// 0x217D70 SegmentHitPolygons(sector, count, first, line): finds where the segment line {+0 start, +0xC end}
// first meets one of count polygons of a collision sector (sector: +0 vertices (16 bytes), +4 polygons (8 bytes:
// three u16 vertex indices, +6 plane index in the low 13 bits), +8 two-byte extra info, +0xC planes (normal,
// distance), +0x14 u16 polygon index list, +0x18 count of vertex-based infos, +0x30 result block). With one polygon
// first is its index, otherwise first indexes the list. With a count of 0 it is handed to 0x2182D8 (unless first
// is 0, which returns 0).
// A polygon is tried when the ends are on opposite sides of its plane or either end is within 0.1 of it; the
// crossing fraction t = -d1 / (d2 - d1) must beat the best so far (starting at 1.1), the crossing point must be
// inside all three edges and d2 - d1 must not be 0. The nearest hit goes to the result block: point, polygon index,
// plane, and two info bytes (from the vertex table +0xC for indices under +0x18, else the +8 table). Returns 1 on
// a hit (also when there is no result block), 0 otherwise; f0 is left as the game leaves it.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x217D70, SegmentHitPolygons, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t sector64 = reg64(ctx, 4), first64 = reg64(ctx, 6), line64 = reg64(ctx, 7);
    const uint32_t sector = static_cast<uint32_t>(sector64), line = static_cast<uint32_t>(line64);
    const uint32_t first = static_cast<uint32_t>(first64);
    int32_t count = static_cast<int32_t>(arg(ctx, 1));

    if (reg64(ctx, 5) == 0)
    {
        if (first64 == 0)
            return ret(ctx, 0u);
        const Frame frame(ctx, 0x60);
        st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 31));
        setReg64(ctx, 8, reg64(ctx, 5));
        setReg64(ctx, 10, sector64);
        setReg64(ctx, 5, first64);
        setReg64(ctx, 6, line64);
        call(rdram, ctx, runtime, 0x2182D8u, {}); // SplitSegmentBsp
        return retVoid(ctx);
    }

    const uint32_t vertices = g.ld32(sector), planes = g.ld32(sector + 0xCu);
    uint32_t list = 0, index, poly;
    if (count == 1)
        index = first;
    else
    {
        list = g.ld32(sector + 0x14u) + first * 2u;
        index = g.ld16(list);
        list += 2u;
    }
    poly = g.ld32(sector + 4u) + index * 8u;

    // PS2RECOMP-QUIRK: float math and compares (mul.s / add.s / sub.s / div.s / neg.s / c.lt.s / c.le.s) round to
    // nearest IEEE here; the EE FPU chops and has no NaN / Inf / denormals; div.s by 0 sets the DZ flag
    float best = fbits(0x3F8CCCCDu); // 1.1
    uint32_t bestPoly = 0, bestIndex = static_cast<uint32_t>(-1);
    float bestPoint[3] = {0, 0, 0};
    float f0 = ctx->f[0];
    const float zero = 0.0f, near = fbits(0x3C23D70Au); // 0.01
    const auto plane = [&](uint32_t p) { return planes + (g.ld16(p + 6u) & 0x1FFFu) * 16u; };
    while (count > 0)
    {
        const uint32_t pl = plane(poly);
        const float nx = g.ldf(pl), ny = g.ldf(pl + 4u), nz = g.ldf(pl + 8u), d = g.ldf(pl + 0xCu);
        const float sx = g.ldf(line), sy = g.ldf(line + 4u), sz = g.ldf(line + 8u);
        const float ex = g.ldf(line + 0xCu), ey = g.ldf(line + 0x10u), ez = g.ldf(line + 0x14u);
        const float d1 = add_s(add_s(add_s(mul_s(nx, sx), mul_s(ny, sy)), mul_s(nz, sz)), d);
        f0 = add_s(add_s(mul_s(nx, ex), mul_s(ny, ey)), mul_s(nz, ez));
        const float d2 = add_s(f0, d);
        const float span = sub_s(d2, d1);
        bool tryIt;
        if (le_s(zero, d1) && lt_s(d2, zero))
            tryIt = true;
        else if (lt_s(d1, zero) && lt_s(zero, d2))
            tryIt = true;
        else
        {
            f0 = mul_s(d1, d1);
            tryIt = lt_s(f0, near);
            if (!tryIt)
            {
                f0 = mul_s(d2, d2);
                tryIt = lt_s(f0, near);
            }
        }
        if (tryIt)
        {
            f0 = neg_s(d1);
            const float t = div_s(f0, span);
            if (lt_s(t, best))
            {
                const float px = add_s(mul_s(sub_s(ex, sx), t), sx);
                f0 = mul_s(sub_s(ey, sy), t);
                const float py = add_s(f0, sy);
                const float pz = add_s(mul_s(sub_s(ez, sz), t), sz);
                const uint32_t v[3] = {vertices + g.ld16(poly) * 16u, vertices + g.ld16(poly + 2u) * 16u,
                                       vertices + g.ld16(poly + 4u) * 16u};
                bool inside = true;
                for (int e = 0; e < 3 && inside; ++e) // edges v0->v1, v1->v2, v2->v0
                {
                    const uint32_t a = v[e], b = v[(e + 1) % 3];
                    const float exx = sub_s(g.ldf(b), g.ldf(a)), eyy = sub_s(g.ldf(b + 4u), g.ldf(a + 4u));
                    const float ezz = sub_s(g.ldf(b + 8u), g.ldf(a + 8u));
                    const float qx = sub_s(px, g.ldf(a)), qy = sub_s(py, g.ldf(a + 4u)), qz = sub_s(pz, g.ldf(a + 8u));
                    const float cx = sub_s(mul_s(eyy, nz), mul_s(ezz, ny));
                    const float cy = sub_s(mul_s(ezz, nx), mul_s(exx, nz));
                    const float cz = sub_s(mul_s(exx, ny), mul_s(eyy, nx));
                    f0 = e == 2 ? nx : ny;
                    inside = lt_s(zero, add_s(add_s(mul_s(qx, cx), mul_s(qy, cy)), mul_s(qz, cz)));
                }
                if (inside)
                {
                    f0 = mul_s(span, span);
                    if (lt_s(zero, f0))
                    {
                        bestPoint[0] = px;
                        bestPoint[1] = py;
                        bestPoint[2] = pz;
                        best = t;
                        bestPoly = poly;
                        bestIndex = index;
                    }
                }
            }
        }
        if (--count == 0)
            break;
        index = g.ld16(list);
        list += 2u;
        poly = g.ld32(sector + 4u) + index * 8u;
    }
    ctx->f[0] = f0;
    if (bestPoly == 0)
        return ret(ctx, 0u);
    const uint32_t result = g.ld32(sector + 0x30u);
    if (result == 0)
        return ret(ctx, 1u);
    for (uint32_t k = 0; k < 3u; ++k)
        g.stf(result + 4u * k, bestPoint[k]);
    g.st32(g.ld32(sector + 0x30u) + 0xCu, bestIndex);
    const uint32_t pl = plane(bestPoly);
    const uint32_t r = g.ld32(sector + 0x30u);
    g.stu64(r + 0x10u, g.ldu64(pl));
    g.st32(r + 0x18u, g.ld32(pl + 8u));
    ctx->f[0] = g.ldf(pl + 0xCu);
    g.stf(g.ld32(sector + 0x30u) + 0x1Cu, ctx->f[0]);
    const uint32_t infoCount = g.ld32(sector + 0x18u);
    const uint32_t info = static_cast<int32_t>(bestIndex) < static_cast<int32_t>(infoCount)
                              ? g.ld32(sector) + bestIndex * 16u + 0xCu
                              : g.ld32(sector + 8u) + (bestIndex - infoCount) * 2u;
    g.st32(g.ld32(sector + 0x30u) + 0x20u, g.ld8(info));
    g.st32(g.ld32(sector + 0x30u) + 0x24u, g.ld8(info + 1u));
    ret(ctx, 1u);
}
