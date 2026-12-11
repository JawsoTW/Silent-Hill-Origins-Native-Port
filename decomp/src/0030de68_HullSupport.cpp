// 0x30DE68 HullSupport (shape, flip, dir, out): the support feature of a convex hull ([shape +0x40]: +4 points, +8 per-point edge
// starts, +0xC face normals, +0x10 per-face edge starts, +0x14 edges of 12 bytes (+0 scale, +4 point, +6 other end, +0xA face), +0x18 edge
// lists) in direction dir: the support point from 0x310030 (with [0x6B3DDC]); over its edges the best edge (dot of the edge with dir,
// times the edge scale) and best face (normal dot dir); a face at least [gp-0x7CC0]: out = its normal and up to 8 of its points (every
// k with k*8 >= n*count, forward or, without flip, backward) into out->+0x50 (made out->+0x10 for under 5), count in +0x54; else an edge
// at least -0.5: out = (edge x dir) x edge made unit (0x2B4830) and both ends; else out = dir and the point; out->+0xC = dot(point, out)
// (left in f0); returns out
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x30DE68, HullSupport, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xA0);
    const uint32_t sp = reg(ctx, 29), shape = arg(ctx, 0), dir = arg(ctx, 2), out = arg(ctx, 3), gp = reg(ctx, 28);
    const bool flip = reg64(ctx, 5) != 0;
    const auto copy12 = [&](uint32_t to, uint32_t from) {
        const uint64_t w = g.ldu64(from);
        const uint32_t z = g.ld32(from + 8);
        g.stu64(to, w);
        g.st32(to + 8, z);
    };
    const auto hull = [&] { return g.ld32(shape + 0x40); };
    const uint32_t kEdge = 12;

    // the support point (its index lands at sp+0x30)
    ctx->f[12] = g.ldf(0x6B3DDCu);
    jal(rdram, ctx, runtime, 0x310030u, {hull(), dir, 0, sp + 0x30});
    const uint32_t point = g.ld16(sp + 0x30);
    copy12(sp + 0x20, g.ld32(hull() + 4) + point * 12);

    // its best edge (bestEdge / edgeDot) and best face (bestFace / faceDot)
    float edgeDot = fbits(0xBF800000u), faceDot = fbits(0xBF800000u);
    uint32_t bestEdge = 0xFFFF, bestFace = 0xFFFF;
    {
        const uint32_t h = hull();
        const uint32_t first = g.ld16(g.ld32(h + 8) + point * 2);
        const uint32_t count = (g.ld16(g.ld32(h + 8) + point * 2 + 2) - first) & 0xFFFF;
        const uint32_t points = g.ld32(h + 4), edges = g.ld32(h + 0x14), lists = g.ld32(h + 0x18);
        const uint32_t p = points + point * 12;
        const float x = g.ldf(dir), y = g.ldf(dir + 4), z = g.ldf(dir + 8);
        for (uint32_t k = 0; k < count; k = (k + 1) & 0xFFFF)
        {
            const uint32_t edge = edges + g.ld16(lists + (first + k) * 2) * kEdge;
            const uint32_t q = points + g.ld16(edge + 6) * 12;
            const float dx = sub_s(g.ldf(q), g.ldf(p)), dy = sub_s(g.ldf(q + 4), g.ldf(p + 4)), dz = sub_s(g.ldf(q + 8), g.ldf(p + 8));
            const float along = mul_s(add_s(add_s(mul_s(dx, x), mul_s(dy, y)), mul_s(dz, z)), g.ldf(edge));
            if (lt_s(edgeDot, along))
            {
                edgeDot = along;
                bestEdge = k;
            }
            const uint32_t n = g.ld32(hull() + 0xC) + g.ld16(edge + 0xA) * 12;
            const float facing = add_s(add_s(mul_s(g.ldf(n), x), mul_s(g.ldf(n + 4), y)), mul_s(g.ldf(n + 8), z));
            if (lt_s(faceDot, facing))
            {
                faceDot = facing;
                bestFace = k;
            }
        }
    }

    if (le_s(g.ldf(gp - 0x7CC0), faceDot))
    {
        // a face: its normal and (up to 8 of) its points
        uint32_t h = hull();
        const uint32_t edge = g.ld32(h + 0x14) +
                              g.ld16(g.ld32(h + 0x18) + (g.ld16(g.ld32(h + 8) + g.ld16(sp + 0x30) * 2) + bestFace) * 2) * kEdge;
        copy12(out, g.ld32(h + 0xC) + g.ld16(edge + 0xA) * 12);
        const uint32_t starts = g.ld32(hull() + 0x10) + g.ld16(edge + 0xA) * 2;
        const uint32_t count = (g.ld16(starts + 2) - g.ld16(starts)) & 0xFFFF;
        if (count < 5)
            g.st32(out + 0x50, out + 0x10);
        g.st16(sp + 0x30, 0);
        for (uint32_t k = 0; k < count; k = (k + 1) & 0xFFFF)
        {
            h = hull();
            const uint32_t start = g.ld16(g.ld32(h + 0x10) + g.ld16(edge + 0xA) * 2);
            const uint32_t at = flip ? start + k : start - 1 + (count - k);
            const uint32_t from = g.ld32(h + 4) + g.ld16(g.ld32(h + 0x14) + at * kEdge + 4) * 12;
            const uint32_t n = g.ld16(sp + 0x30);
            if (!(static_cast<int32_t>(k * 8) < static_cast<int32_t>(n * count)))
            {
                g.st16(sp + 0x30, n + 1);
                copy12(g.ld32(out + 0x50) + n * 16, from);
            }
        }
        g.st16(out + 0x54, g.ld8(sp + 0x30));
    }
    else if (le_s(fbits(0xBF000000u), edgeDot))
    {
        // an edge: the normal (edge x dir) x edge, and both ends
        const uint32_t h = hull();
        const uint32_t at = g.ld16(sp + 0x30);
        const uint32_t edge = g.ld32(h + 0x14) + g.ld16(g.ld32(h + 0x18) + (g.ld16(g.ld32(h + 8) + at * 2) + bestEdge) * 2) * kEdge;
        const uint32_t points = g.ld32(h + 4);
        const uint32_t p = points + at * 12, q = points + g.ld16(edge + 6) * 12;
        const float ex = sub_s(g.ldf(q), g.ldf(p)), ey = sub_s(g.ldf(q + 4), g.ldf(p + 4)), ez = sub_s(g.ldf(q + 8), g.ldf(p + 8));
        const float x = g.ldf(dir), y = g.ldf(dir + 4), z = g.ldf(dir + 8);
        const float cx = sub_s(mul_s(ey, z), mul_s(ez, y));
        const float cy = sub_s(mul_s(ez, x), mul_s(ex, z));
        const float cz = sub_s(mul_s(ex, y), mul_s(ey, x));
        g.stf(out + 8, sub_s(mul_s(cx, ey), mul_s(cy, ex)));
        g.stf(out + 4, sub_s(mul_s(cz, ex), mul_s(cx, ez)));
        g.stf(out, sub_s(mul_s(cy, ez), mul_s(cz, ey)));
        jal(rdram, ctx, runtime, 0x2B4830u, {out, out});
        g.st32(out + 0x50, out + 0x10);
        copy12(out + 0x10, sp + 0x20);
        copy12(g.ld32(out + 0x50) + 0x10, g.ld32(hull() + 4) + g.ld16(edge + 6) * 12);
        g.st16(out + 0x54, 2);
    }
    else
    {
        // the point alone
        copy12(out, dir);
        g.st32(out + 0x50, out + 0x10);
        copy12(out + 0x10, sp + 0x20);
        g.st16(out + 0x54, 1);
    }
    const float d = add_s(add_s(mul_s(g.ldf(sp + 0x20), g.ldf(out)), mul_s(g.ldf(sp + 0x24), g.ldf(out + 4))),
                          mul_s(g.ldf(sp + 0x28), g.ldf(out + 8)));
    g.stf(out + 0xC, d);
    ctx->f[0] = d;
    ret(ctx, out);
}
