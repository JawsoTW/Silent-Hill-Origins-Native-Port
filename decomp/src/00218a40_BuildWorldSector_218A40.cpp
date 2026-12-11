// 0x218A40 BuildWorldSector(builder): turns a world-import builder into one world sector (0x34 bytes, from
// 0x2023C0 + Clear48_RetObj 0x218748). Allocates (0x202490) and fills the sector's arrays: vertices (copied one by
// one through AddScaled16 0x21AD10) and the extra vertices past them, then normals from the builder's vertex nodes
// (12 bytes and a float, at each node's index); builds the BSP tree (CopyGroupList 0x21B060, BuildBspTree
// 0x219350), then takes every polygon off the builder's list: its flags get the dominant axis of its normal (0 x,
// 1 y, 2 z, plus 3 when that component is negative) in bits 13+, its three vertex indexes (ListNth10 0x21AF08), its
// material written into the vertex slot it is numbered by, and it goes into the tree (InsertPolygonBsp 0x218E00).
// Last the material and triangle arrays are allocated and 0x219B28 finishes. Returns the sector.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x218A40, BuildWorldSector, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t b = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    const int saves[4][2] = {{16, 0x90}, {17, 0x80}, {18, 0x70}, {19, 0x60}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x50), reg64(ctx, 31));
    const auto fn = [&](uint32_t addr, std::initializer_list<uint32_t> args) {
        call(rdram, ctx, runtime, addr, args);
        return static_cast<uint32_t>(reg64(ctx, 2));
    };
    const auto alloc = [&](uint32_t size) { return fn(0x202490u, {size, 2u}); };
    const auto copy12 = [&](uint32_t to, uint32_t from) { // ldl/ldr + lw, sdl/sdr + sw
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8u, g.ld32(from + 8u));
    };
    const auto sector = [&]() { return g.ld32(b + 0x30u); };
    const auto lt = [](uint32_t x, uint32_t y) { return static_cast<int32_t>(x) < static_cast<int32_t>(y); };

    g.st32(b + 0x14u, 0u);
    const uint32_t total = fn(0x21B1B0u, {g.ld32(b + 8u)});  // CountList0C
    const uint32_t numVerts = fn(0x21AD20u, {g.ld32(b + 4u)}); // GetAt13880
    const uint32_t raw = fn(0x2023C0u, {0x34u, 2u});
    g.st32(b + 0x30u, fn(0x218748u, {raw})); // Clear48_RetObj
    g.st32(sector() + 0x1Cu, total);
    g.st32(sector() + 4u, alloc(g.ld32(sector() + 0x1Cu) << 3));
    g.st32(sector() + 0x20u, total - numVerts);
    if (lt(0u, g.ld32(sector() + 0x20u)))
        g.st32(sector() + 8u, alloc(g.ld32(sector() + 0x20u) << 1));
    else
        g.st32(sector() + 0x20u, 0u);
    g.st32(sector() + 0x18u, numVerts);
    g.st32(sector(), alloc(g.ld32(sector() + 0x18u) << 4));
    for (uint32_t i = 0; lt(i, numVerts); ++i)
    {
        if (i != 0)
            setReg(ctx, 6, 1u); // a2 still holds the loop test
        const uint32_t v = fn(0x21AD10u, {g.ld32(b + 4u), i}); // AddScaled16
        copy12(g.ld32(sector()) + i * 16u, v);
        setReg(ctx, 5, g.ld32(v + 8u));
        setReg(ctx, 6, 0u);
    }

    const uint32_t groups = fn(0x21B060u, {g.ld32(b + 8u)}); // CopyGroupList
    const uint32_t tree = fn(0x219350u, {b, groups, 0u});   // BuildBspTree
    const uint32_t numNormals = fn(0x21ACA0u, {g.ld32(b)}); // GetField4
    g.st32(sector() + 0x24u, numNormals);
    g.st32(sector() + 0xCu, alloc(g.ld32(sector() + 0x24u) << 4));
    uint32_t node = g.ld32(g.ld32(b));
    for (uint32_t n = numNormals; lt(0u, n); --n)
    {
        copy12(g.ld32(sector() + 0xCu) + g.ld32(node + 0x14u) * 16u, node);
        g.st32(g.ld32(sector() + 0xCu) + g.ld32(node + 0x14u) * 16u + 0xCu, g.ld32(node + 0xCu));
        node = g.ld32(node + 0x10u);
    }

    g.st32(b + 0x24u, 0u);
    uint32_t tri = g.ld32(sector() + 4u);
    for (uint32_t poly = g.ld32(g.ld32(b + 8u)); poly != 0; poly = g.ld32(g.ld32(b + 8u)))
    {
        fn(0x21AFD8u, {g.ld32(b + 8u), poly}); // ListRemoveC
        g.st16(tri + 6u, g.ld16(g.ld32(poly) + 0x14u));
        const uint32_t normal = g.ld32(poly);
        const uint64_t xy = g.ldu64(normal);
        g.stu64(frame.at(0x10), xy);
        g.st32(frame.at(0x18), g.ld32(normal + 8u));
        const float x = g.ldf(frame.at(0x10)), y = g.ldf(frame.at(0x14)), z = g.ldf(frame.at(0x18));
        // PS2RECOMP-QUIRK: mul.s / c.lt.s with host float rules (rounding, NaN, Inf, denormals)
        const float xx = mul_s(x, x), yy = mul_s(y, y), zz = mul_s(z, z);
        g.stf(frame.at(0), xx);
        g.stf(frame.at(4), yy);
        g.stf(frame.at(8), zz);
        uint32_t axis;
        float major;
        if (lt_s(yy, xx) && lt_s(zz, xx))
            axis = 0, major = x;
        else if (lt_s(yy, xx) || !lt_s(zz, yy))
            axis = 2, major = z;
        else
            axis = 1, major = y;
        if (lt_s(major, 0.0f))
            axis += 3u;
        g.st16(tri + 6u, static_cast<uint16_t>(g.ld16(tri + 6u) | axis << 13));
        setReg64(ctx, 8, xy); // t0 still holds the normal's first 8 bytes
        g.st16(tri, static_cast<uint16_t>(fn(0x21AF08u, {poly, 0u}))); // ListNth10
        g.st16(tri + 2u, static_cast<uint16_t>(fn(0x21AF08u, {poly, 1u})));
        g.st16(tri + 4u, static_cast<uint16_t>(fn(0x21AF08u, {poly, 2u})));
        // the polygon's material goes into the vertex slot it is numbered by (the extra slots past the vertices)
        const uint32_t s = sector(), index = g.ld32(b + 0x24u), nv = g.ld32(s + 0x18u);
        const uint32_t slot = lt(index, nv) ? g.ld32(s) + index * 16u + 0xCu : g.ld32(s + 8u) + (index - nv) * 2u;
        g.st8(slot, g.ld8(poly + 0x14u));
        tri += 8u;
        g.st8(slot + 1u, static_cast<uint8_t>(static_cast<int32_t>(g.ld32(poly + 0x14u)) >> 8));
        fn(0x218E00u, {b, tree, poly, 0u}); // InsertPolygonBsp
        g.st32(b + 0x24u, g.ld32(b + 0x24u) + 1u);
    }

    const uint32_t numMaterials = g.ld32(b + 0x14u);
    g.st32(sector() + 0x28u, g.ld32(b + 0xCu));
    g.st32(sector() + 0x10u, alloc(g.ld32(sector() + 0x28u) << 3));
    g.st32(sector() + 0x2Cu, numMaterials);
    g.st32(sector() + 0x14u, alloc(g.ld32(sector() + 0x2Cu) << 1));
    g.st32(sector() + 0x28u, 0u);
    g.st32(sector() + 0x2Cu, 0u);
    fn(0x219B28u, {b, tree});
    const uint32_t result = sector();
    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), 16);
    ret(ctx, result);
}
