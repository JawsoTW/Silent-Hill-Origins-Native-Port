// 0x218E00 InsertPolygonBsp(owner, node, poly, side): files a polygon into a BSP tree (nodes: leaf flag +0,
// plane +4, back +8, front +0xC; in a leaf +8 counts and +0xC heads its entries). No node: the polygon is freed
// (0x21B318). A leaf gets a new 8-byte entry from the allocator hook at 0x7310E0 (owner +0x2C, kind 5) holding
// owner +0x24, and both counts (owner +0x14, leaf +8) go up before the polygon is freed. Otherwise
// ClassifyPolygon_21A288 decides: behind (0) goes back, in front (1) goes front, on the plane (2) goes by the
// sign of the plane normal . the polygon's first point (side -1 / 1), and straddling (3) clips a copy
// (0x21AD30, 0x21A468) against the plane and its negation (NegateVec4 0x21AAF8) and files both halves.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x218E00, InsertPolygonBsp, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), node = arg(ctx, 1), poly = arg(ctx, 2), side = arg(ctx, 3);
    const Frame frame(ctx, 0x80);
    const int saves[5][2] = {{17, 0x60}, {18, 0x50}, {19, 0x40}, {20, 0x30}, {16, 0x70}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));

    if (node == 0)
    {
        (static_cast<void>(call(rdram, ctx, runtime, 0x21B318u, {poly})), retVoid(ctx)); // free the polygon
        return;
    }
    if (g.ld32(node) != 0) // a leaf
    {
        const uint32_t entry = call(rdram, ctx, runtime, g.ld32(0x7310E0u), {g.ld32(owner + 0x2Cu), 5u});
        const uint32_t tag = g.ld32(owner + 0x24u);
        g.st32(entry + 4u, tag);
        g.st32(entry, g.ld32(node + 0xCu));
        g.st32(node + 0xCu, entry);
        g.st32(owner + 0x14u, g.ld32(owner + 0x14u) + 1u);
        g.st32(node + 8u, g.ld32(node + 8u) + 1u);
        (static_cast<void>(call(rdram, ctx, runtime, 0x21B318u, {poly, tag})), retVoid(ctx));
        return;
    }

    const int32_t where = static_cast<int32_t>(call(rdram, ctx, runtime, 0x21A288u, {poly, g.ld32(node + 4u)})); // ClassifyPolygon
    switch (where)
    {
    case 0:
        (static_cast<void>(call(rdram, ctx, runtime, 0x218E00u, {owner, g.ld32(node + 8u), poly, side})), retVoid(ctx));
        return;
    case 1:
        (static_cast<void>(call(rdram, ctx, runtime, 0x218E00u, {owner, g.ld32(node + 0xCu), poly, side})), retVoid(ctx));
        return;
    case 2:
    {
        // PS2RECOMP-QUIRK: float math (mul.s / add.s) and the compare (c.lt.s) follow host IEEE rules here
        const uint32_t point = g.ld32(poly), plane = g.ld32(node + 4u);
        const float p0 = g.ldf(point), p1 = g.ldf(point + 4u), p2 = g.ldf(point + 8u);
        const float d0 = mul_s(g.ldf(plane), p0), d1 = mul_s(g.ldf(plane + 4u), p1);
        const float d2 = mul_s(g.ldf(plane + 8u), p2);
        const float dot = add_s(add_s(d0, d1), d2);
        ctx->f[0] = dot;
        ctx->f[1] = d2;
        ctx->f[2] = d1;
        ctx->f[3] = p2;
        ctx->f[4] = 0.0f;
        if (lt_s(0.0f, dot))
            (static_cast<void>(call(rdram, ctx, runtime, 0x218E00u, {owner, g.ld32(node + 0xCu), poly, 1u})), retVoid(ctx));
        else
            (static_cast<void>(call(rdram, ctx, runtime, 0x218E00u, {owner, g.ld32(node + 8u), poly, 0xFFFFFFFFu})), retVoid(ctx));
        return;
    }
    case 3:
    {
        const uint32_t copy = call(rdram, ctx, runtime, 0x21AD30u, {poly}); // CloneRingList
        const uint32_t plane = g.ld32(node + 4u);
        const uint32_t flipped = frame.at(0);
        const uint64_t w0 = g.ldu64(plane), w1 = g.ldu64(plane + 8u), w2 = g.ldu64(plane + 0x10u);
        g.stu64(flipped, w0);
        g.stu64(flipped + 8u, w1);
        g.stu64(flipped + 0x10u, w2);
        setReg64(ctx, 2, w0);
        setReg64(ctx, 5, w1);
        setReg64(ctx, 6, w2);
        call(rdram, ctx, runtime, 0x21AAF8u, {flipped}); // NegateVec4
        call(rdram, ctx, runtime, 0x21A468u, {poly, g.ld32(node + 4u)});
        call(rdram, ctx, runtime, 0x21A468u, {copy, flipped});
        call(rdram, ctx, runtime, 0x218E00u, {owner, g.ld32(node + 8u), poly, side});
        (static_cast<void>(call(rdram, ctx, runtime, 0x218E00u, {owner, g.ld32(node + 0xCu), copy, side})), retVoid(ctx));
        return;
    }
    default:
        ret(ctx, where < 0 ? 1u : 3u);
        return;
    }
}
