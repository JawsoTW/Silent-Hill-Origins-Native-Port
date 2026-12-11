// 0x219720 BuildBspNode(builder, polys, depth): builds a BSP tree from a polygon list (CountList0C 0x21B1B0;
// nodes linked by +0xC, plane key +0). An empty list or depth 50 gives a leaf (16 bytes from the hook at 0x7310E0
// with builder +0x28 and kind 5: {1, 0, 0, 0}; builder +0x10 counts them) after freeing the list (0x21AF40, 3).
// Otherwise the list is sorted (0x21B1E0), the area of the polygons on each plane added up (PolygonArea
// 0x21A130, up to 49 planes), and the plane with the most area splits the list (0x21A758 into back / front lists
// on the stack) under a new node {0, plane, back, front} (builder +0xC counts them), built down both sides.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x219720, BuildBspNode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t builder = arg(ctx, 0), polys = arg(ctx, 1);
    const int32_t depth = static_cast<int32_t>(arg(ctx, 2));
    const Frame frame(ctx, 0x250);
    const int saves[9][2] = {{19, 0x210}, {21, 0x1F0}, {16, 0x240}, {17, 0x230}, {18, 0x220}, {20, 0x200}, {22, 0x1E0}, {23, 0x1D0}, {30, 0x1C0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x1B0), reg64(ctx, 31));

    const uint32_t count = call(rdram, ctx, runtime, 0x21B1B0u, {polys}); // CountList0C
    if (depth >= 50 || count == 0)
    {
        call(rdram, ctx, runtime, 0x21B1B0u, {polys});
        if (polys != 0)
            call(rdram, ctx, runtime, 0x21AF40u, {polys, 3u}); // DtorList21B318
        const uint32_t leaf = call(rdram, ctx, runtime, g.ld32(0x7310E0u), {g.ld32(builder + 0x28u), 5u});
        g.st32(leaf + 4u, 0u);
        g.st32(leaf, 1u);
        g.st32(leaf + 0xCu, 0u);
        g.st32(leaf + 8u, 0u);
        g.st32(builder + 0x10u, g.ld32(builder + 0x10u) + 1u);
        ret(ctx, leaf);
        return;
    }

    call(rdram, ctx, runtime, 0x21B1E0u, {polys}); // SortListByKey
    const uint32_t keys = frame.at(0), areas = frame.at(0xD0);
    int32_t planes = 0;
    for (uint32_t p = g.ld32(polys); p != 0;)
    {
        const uint32_t key = g.ld32(p);
        g.st32(keys + static_cast<uint32_t>(planes) * 4u, key);
        g.st32(areas + static_cast<uint32_t>(planes) * 4u, 0u);
        int32_t at = 0;
        while (g.ld32(keys + static_cast<uint32_t>(at) * 4u) != key)
            ++at;
        if (at == planes)
            ++planes;
        call(rdram, ctx, runtime, 0x21A130u, {p}); // PolygonArea, in f0
        // PS2RECOMP-QUIRK: float math (add.s) and compares (c.lt.s) follow host IEEE rules here
        g.stf(areas + static_cast<uint32_t>(at) * 4u, add_s(g.ldf(areas + static_cast<uint32_t>(at) * 4u), ctx->f[0]));
        ctx->f[1] = g.ldf(areas + static_cast<uint32_t>(at) * 4u);
        p = g.ld32(p + 0xCu);
        if (p == 0 || planes >= 49)
            break;
    }
    int32_t best = 0;
    float most = g.ldf(areas);
    for (int32_t k = 1; k < planes; ++k)
    {
        ctx->f[0] = g.ldf(areas + static_cast<uint32_t>(k) * 4u);
        if (lt_s(most, ctx->f[0]))
        {
            most = ctx->f[0];
            best = k;
        }
    }
    ctx->f[1] = most;
    const uint32_t plane = g.ld32(keys + static_cast<uint32_t>(best) * 4u);
    setReg(ctx, 6, keys + static_cast<uint32_t>(best) * 4u);
    const uint32_t node = call(rdram, ctx, runtime, g.ld32(0x7310E0u), {g.ld32(builder + 0x28u), 5u});
    g.st32(node, 0u);
    g.st32(builder + 0xCu, g.ld32(builder + 0xCu) + 1u);
    g.st32(node + 4u, plane);
    const uint32_t back = frame.at(0x1A0), front = frame.at(0x1A4);
    call(rdram, ctx, runtime, 0x21A758u, {polys, plane, back, front, 1u}); // split by the plane
    if (polys != 0)
        call(rdram, ctx, runtime, 0x21AF40u, {polys, 3u});
    g.st32(node + 8u, call(rdram, ctx, runtime, 0x219720u, {builder, g.ld32(back), static_cast<uint32_t>(depth + 1)}));
    g.st32(node + 0xCu, call(rdram, ctx, runtime, 0x219720u, {builder, g.ld32(front), static_cast<uint32_t>(depth + 1)}));
    ret(ctx, node);
}
