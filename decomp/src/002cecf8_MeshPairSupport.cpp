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
