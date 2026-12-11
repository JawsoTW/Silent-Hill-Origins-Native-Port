// 0x115010 BuildEdgePlanes_115010(area): builds the edge planes of the area's polygon (GetField0_196A80
// (0x196A80)(+0xA8): a count, then points of 12 bytes). +0x204 = the count, +0x208 = room for one 0x3C-byte plane
// each
// (func_202490 (0x202490)), the floor normal +0x1E8 = (0, 1, 0). Every point is flattened to the mean height (kept
// negated
// in +0x200). For each edge (point i to the next) the plane holds the edge's direction (+0x10, Vec3Normalize_24EA20
// (0x24EA20)), the two ends (+0x24, +0x30) and their distances along it (+0x1C, +0x20), and the edge's outward normal
// (edge x floor normal, normalised, at +0) with its distance (+0xC = -normal . start).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x115010, BuildEdgePlanes_115010, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t area = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const uint32_t edge = frame.at(0x10), side = frame.at(0x20);
    const uint32_t poly = call(rdram, ctx, runtime, 0x196A80u, {area + 0xA8});
    const int32_t n = static_cast<int32_t>(g.ld32(poly));
    g.st32(area + 0x204, static_cast<uint32_t>(n));
    const uint32_t planes = call(rdram, ctx, runtime, 0x202490u, {static_cast<uint32_t>(n) * 0x3C, 2});
    const float zero = 0.0f, one = 1.0f;
    g.st32(frame.at(0), 0);
    g.stf(area + 0x1EC, one);
    g.st32(area + 0x208, planes);
    g.st32(frame.at(4), 0);
    g.st32(frame.at(8), 0);
    g.stf(area + 0x1F0, zero);
    g.stf(area + 0x1E8, zero);
    float sum = zero;
    for (int32_t i = 0; i < n; ++i)
        sum = FPU_ADD_S(sum, g.ldf(g.ld32(poly + 4) + 4 + 0xC * i));
    const float count = FPU_CVT_S_W(static_cast<int32_t>(g.ld32(area + 0x204)));
    if (count == 0.0f)
        ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
    ctx->f[0] = FPU_DIV_S(FPU_NEG_S(sum), count);
    g.stf(area + 0x200, ctx->f[0]);
    uint32_t v0 = g.ld32(area + 0x204);
    if (static_cast<int32_t>(v0) > 0)
    {
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(area + 0x204)); ++i)
        {
            ctx->f[0] = FPU_NEG_S(g.ldf(area + 0x200));
            g.stf(g.ld32(poly + 4) + 0xC * i + 4, ctx->f[0]);
        }
        v0 = 0;
    }
    auto dot = [&](uint32_t a, uint32_t b) {
        return FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(a), g.ldf(b)), FPU_MUL_S(g.ldf(a + 4), g.ldf(b + 4))),
                         FPU_MUL_S(g.ldf(a + 8), g.ldf(b + 8)));
    };
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(area + 0x204)); ++i)
    {
        const int32_t count2 = static_cast<int32_t>(g.ld32(area + 0x204));
        const int32_t next = (i + 1) % count2;
        const uint32_t points = g.ld32(poly + 4);
        const uint32_t from = points + 0xC * i, to = points + 0xC * next;
        for (uint32_t k = 0; k < 0xC; k += 4)
            g.stf(edge + k, FPU_SUB_S(g.ldf(to + k), g.ldf(from + k)));
        const uint32_t plane = g.ld32(area + 0x208) + 0x3C * i;
        call(rdram, ctx, runtime, 0x24EA20u, {plane + 0x10, edge});
        for (uint32_t k = 0; k < 0xC; k += 4)
            g.st32(plane + 0x24 + k, g.ld32(g.ld32(poly + 4) + 0xC * i + k));
        const int32_t edgeCount = static_cast<int32_t>(g.ld32(area + 0x204));
        const int32_t end = (i + 1 + edgeCount) % edgeCount;
        for (uint32_t k = 0; k < 0xC; k += 4)
            g.st32(plane + 0x30 + k, g.ld32(g.ld32(poly + 4) + 0xC * end + k));
        g.stf(plane + 0x1C, dot(plane + 0x10, plane + 0x24));
        g.stf(plane + 0x20, dot(plane + 0x10, plane + 0x30));
        // edge x floor normal, each part as the game works it out
        const float ex = g.ldf(edge), ey = g.ldf(edge + 4), ez = g.ldf(edge + 8);
        const float nx = g.ldf(area + 0x1E8), ny = g.ldf(area + 0x1EC), nz = g.ldf(area + 0x1F0);
        g.stf(side + 0, FPU_SUB_S(FPU_MUL_S(ey, nz), FPU_MUL_S(ez, ny)));
        g.stf(side + 8, FPU_SUB_S(FPU_MUL_S(ex, ny), FPU_MUL_S(ey, nx)));
        g.stf(side + 4, FPU_SUB_S(FPU_MUL_S(ez, nx), FPU_MUL_S(ex, nz)));
        setReg(ctx, 6, g.ld32(poly + 4)); // a2: the points, left from the copy
        call(rdram, ctx, runtime, 0x24EA20u, {plane, side});
        const uint32_t start = g.ld32(poly + 4) + 0xC * i;
        const float px = FPU_MUL_S(g.ldf(plane), g.ldf(start)), py = FPU_MUL_S(g.ldf(plane + 4), g.ldf(start + 4));
        ctx->f[0] = FPU_MUL_S(g.ldf(plane + 8), g.ldf(start + 8));
        g.stf(plane + 0xC, FPU_NEG_S(FPU_ADD_S(FPU_ADD_S(px, py), ctx->f[0])));
        v0 = 0;
    }
    ret(ctx, v0);
}
