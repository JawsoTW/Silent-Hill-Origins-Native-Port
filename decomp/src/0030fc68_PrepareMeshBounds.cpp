// 0x30FC68 PrepareMeshBounds (mesh): for each of the +0x20 edges (12 bytes each at +0x14; vertex numbers at +4 / +6, vertices of 12
// bytes at +4) stores 1 / length at the edge's +0 (the length itself when it is 0); starts the box +0x30 (max) / +0x40 (min) at vertex 0
// and grows it over the other +0x1C vertices (0x2B4390(box, v)); centre +0x50 = min + size / 2, radius +0x5C = the largest size / 2;
// then 0x2B4588(centre, centre, v) for every vertex; sets bit 0 of +0x94 (left in v0)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x30FC68, PrepareMeshBounds, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t sp = reg(ctx, 29), mesh = arg(ctx, 0);
    const float zero = fbits(0), one = fbits(0x3F800000u), half = fbits(0x3F000000u);

    // edges: inverse lengths
    const uint32_t edgeCount = g.ld16(mesh + 0x20);
    for (uint32_t i = 0; i < edgeCount; i = (i + 1) & 0xFFFF)
    {
        const uint32_t edge = g.ld32(mesh + 0x14) + i * 12, verts = g.ld32(mesh + 4);
        const uint32_t a = verts + g.ld16(edge + 4) * 12, b = verts + g.ld16(edge + 6) * 12;
        const float dx = sub_s(g.ldf(a), g.ldf(b)), dy = sub_s(g.ldf(a + 4), g.ldf(b + 4)), dz = sub_s(g.ldf(a + 8), g.ldf(b + 8));
        const float length = sqrt_s(add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), mul_s(dz, dz)));
        g.stf(edge, length);
        if (!eq_s(length, zero))
            g.stf(edge, div_s(one, length));
        ctx->f[0] = length;
    }

    // the box starts at vertex 0 and grows over the rest
    const uint32_t first = g.ld32(mesh + 4);
    g.stu64(mesh + 0x40, g.ldu64(first));
    g.st32(mesh + 0x48, g.ld32(first + 8));
    const uint32_t first2 = g.ld32(mesh + 4);
    g.stu64(mesh + 0x30, g.ldu64(first2));
    g.st32(mesh + 0x38, g.ld32(first2 + 8));
    for (uint32_t i = 1; i < g.ld16(mesh + 0x1C); i = (i + 1) & 0xFFFF)
        jal(rdram, ctx, runtime, 0x2B4390u, {mesh + 0x30, g.ld32(mesh + 4) + i * 12});

    // centre and radius
    const float minX = g.ldf(mesh + 0x40), minY = g.ldf(mesh + 0x44), minZ = g.ldf(mesh + 0x48);
    const float sx = sub_s(g.ldf(mesh + 0x30), minX), sy = sub_s(g.ldf(mesh + 0x34), minY), sz = sub_s(g.ldf(mesh + 0x38), minZ);
    g.stf(sp, sx);
    g.stf(sp + 4, sy);
    g.stf(sp + 8, sz);
    const float hx = mul_s(sx, half);
    g.stf(mesh + 0x50, add_s(minX, hx));
    g.stf(mesh + 0x54, add_s(minY, mul_s(sy, half)));
    g.stf(mesh + 0x58, add_s(minZ, mul_s(sz, half)));
    g.stf(mesh + 0x5C, mul_s(max_s(sx, max_s(sy, sz)), half));
    ctx->f[0] = hx;
    for (uint32_t i = 0; i < g.ld16(mesh + 0x1C); i = (i + 1) & 0xFFFF)
        jal(rdram, ctx, runtime, 0x2B4588u, {mesh + 0x50, mesh + 0x50, g.ld32(mesh + 4) + i * 12});

    const uint32_t flags = g.ld32(mesh + 0x94) | 1;
    g.st32(mesh + 0x94, flags);
    ret(ctx, flags);
}
