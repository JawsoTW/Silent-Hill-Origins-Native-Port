// 0x1A6818 SmoothPath_1A6818(nav, path): pulls the path (+0xC, nodes linked by +4) tight. For each node with a
// node before and after it: its portal is the edge (+0x22, to the next corner, 0..2) of its cell (+0x20 in the
// cell table at *(nav +0x14): +4 the count, +8 the 0x30-byte cells, corners at +4 / +0xC, 0xC apart). Where the
// straight line from the node before to the node after crosses the portal (Intersect2D_1A55D8 answering 2 or 3)
// the node moves there; else to the portal's middle. Either way its height comes from the cell's plane
// (PlaneOf_1A6ED0) when that is not vertical. Then works out (and leaves on the stack) the flat directions to its
// neighbours, and SnapToFloor_1A8020 the node before in its own cell.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A6818, SmoothPath_1A6818, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t nav = arg(ctx, 0), path = arg(ctx, 1);
    const Frame frame(ctx, 0x1B0);
    auto at = [&](uint32_t off) { return frame.at(off); };
    auto copy2 = [&](uint32_t dst, uint32_t src) { g.stu64(dst, g.ldu64(src)); }; // x and z (two words)
    auto cellOf = [&](uint32_t node) -> uint32_t {
        const uint32_t table = g.ld32(nav + 0x14), cells = g.ld32(table + 8), index = g.ld16(node + 0x20);
        if (cells == 0 || index >= g.ld32(table + 4))
            return 0;
        return cells + index * 0x30;
    };
    // the flat vector at v from minus from, normalized in place (0 stays 0; sqrtf only for a NaN root)
    auto flatDir = [&](uint32_t v, uint32_t scratch, uint32_t to, uint32_t from) {
        copy2(scratch, to);
        g.stf(scratch, FPU_SUB_S(g.ldf(scratch), g.ldf(from)));
        g.stf(scratch + 4, FPU_SUB_S(g.ldf(scratch + 4), g.ldf(from + 4)));
        copy2(v, scratch);
        const float x = g.ldf(v), z = g.ldf(v + 4);
        const float lenSq = FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(z, z));
        if (setCC(ctx, FPU_C_EQ_S(lenSq, 0.0f)))
        {
            g.st32(v + 4, 0);
            g.st32(v, 0);
            return;
        }
        float len = FPU_SQRT_S(lenSq);
        if (!setCC(ctx, FPU_C_EQ_S(len, len)))
        {
            ctx->f[12] = lenSq;
            call(rdram, ctx, runtime, 0x26D4B8u, {});
            len = ctx->f[0];
        }
        const float k = FPU_DIV_S(1.0f, len);
        g.stf(v, FPU_MUL_S(g.ldf(v), k));
        g.stf(v + 4, FPU_MUL_S(g.ldf(v + 4), k));
    };

    uint32_t before = g.ld32(path + 0xC), node = g.ld32(before + 4);
    if (node == 0)
    {
        retVoid(ctx);
        return;
    }
    for (uint32_t after = g.ld32(node + 4); after != 0; after = g.ld32(after + 4))
    {
        const uint32_t cell = cellOf(node);
        const uint32_t edge = g.ld16(node + 0x22), nextEdge = edge + 1 > 2 ? 0u : edge + 1;
        const uint32_t cornerA = cell + 4 + edge * 0xC, cornerB = cell + 4 + nextEdge * 0xC;
        const uint32_t a = at(0x20), b = at(0x30); // the portal's two ends, flat (x, z)
        g.st32(a + 4, g.ld32(cornerA + 8));
        g.st32(a, g.ld32(cornerA));
        g.st32(b, g.ld32(cornerB));
        g.st32(b + 4, g.ld32(cornerB + 8));
        copy2(at(0), a);
        copy2(at(8), b);
        g.st32(at(0x18), 0);
        copy2(a, at(0));
        copy2(b, at(8));
        const uint32_t from = at(0x60), to = at(0x70); // the line from the node before to the node after, flat
        g.st32(from, g.ld32(before + 0x10));
        g.st32(from + 4, g.ld32(before + 0x18));
        g.st32(to, g.ld32(after + 0x10));
        g.st32(to + 4, g.ld32(after + 0x18));
        copy2(at(0x40), from);
        copy2(at(0x48), to);
        g.st32(at(0x58), 0);
        const uint32_t crossing = call(rdram, ctx, runtime, 0x1A55D8u, {at(0x40), at(0), from});
        const uint32_t spot = at(0x80); // the new place (x, y, z)
        g.st32(spot, g.ld32(from));
        g.st32(spot + 8, g.ld32(from + 4));
        g.st32(spot + 4, 0);
        call(rdram, ctx, runtime, 0x1A6ED0u, {at(0x90), cell});
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(at(0xB0) + o, g.ld32(at(0x90) + o));
        const float ny = g.ldf(at(0xB4)), d = g.ldf(at(0xA0));
        if (!setCC(ctx, FPU_C_EQ_S(ny, 0.0f))) // the height on the cell's plane
        {
            const float sum = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(g.ldf(at(0xB0)), g.ldf(spot)),
                                                  FPU_MUL_S(g.ldf(at(0xB8)), g.ldf(spot + 8))), d);
            g.stf(spot + 4, FPU_DIV_S(-sum, ny));
        }
        if (crossing - 2 >= 2) // no crossing: the portal's middle (the end facing the line is picked, then not used)
        {
            flatDir(at(0x90), at(0xA0), b, a);
            flatDir(at(0xA0), at(0xB0), from, a);
            const float side =
                FPU_ADD_S(FPU_MUL_S(g.ldf(at(0x90)), g.ldf(from)), FPU_MUL_S(g.ldf(at(0x94)), g.ldf(from + 4)));
            const uint32_t end = setCC(ctx, FPU_C_LT_S(0.0f, side)) ? b : a;
            g.st32(spot, g.ld32(end));
            g.st32(spot + 8, g.ld32(end + 4));
            g.stf(spot, FPU_MUL_S(FPU_ADD_S(g.ldf(a), g.ldf(b)), 0.5f));
            g.stf(spot + 8, FPU_MUL_S(FPU_ADD_S(g.ldf(a + 4), g.ldf(b + 4)), 0.5f));
        }
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(node + 0x10 + o, g.ld32(spot + o));
        // the flat directions from the node to its neighbours (worked out, not used)
        g.st32(at(0x90), g.ld32(before + 0x10));
        g.st32(at(0x94), g.ld32(before + 0x18));
        g.st32(at(0xA0), g.ld32(node + 0x10));
        g.st32(at(0xA4), g.ld32(node + 0x18));
        g.st32(at(0xB0), g.ld32(after + 0x10));
        g.st32(at(0xB4), g.ld32(after + 0x18));
        flatDir(at(0xC0), at(0xD0), at(0x90), at(0xA0));
        flatDir(at(0xD0), at(0xE0), at(0xB0), at(0xA0));
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(at(0xE0) + o, g.ld32(before + 0x10 + o));
        const uint32_t beforeCell = cellOf(before);
        setReg(ctx, 7, g.ld32(before + 0x18)); // a3: left by the copy
        call(rdram, ctx, runtime, 0x1A8020u, {beforeCell, at(0xE0)});
        before = node;
        node = after;
    }
    retVoid(ctx);
}
