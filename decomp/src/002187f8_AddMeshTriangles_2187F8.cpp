// 0x2187F8 AddMeshTriangles(builder, mesh): turns a mesh's triangles (+4, 8 bytes: three u16 vertex indexes and a
// material; count u16 +0x84; vertices +8, 12 bytes) into polygons for a BSP build. The triangle count is added to
// the total at 0x5C02B8. Each corner goes through the builder's vertex table (builder +4: FindOrAddVertex
// 0x219BB0, AddScaled16 0x21AD10, corners in the order 0, 2, 1); a ring record (0x21B2D8) gets the three corners
// (0x21AE20) and flags builder +0x18 | material << 8 (+0x14). Unless 0x219D08(record, builder +0) rejects it,
// it is pushed on the builder's list (+8, 0x21AFA8); a rejected one is freed (0x21B318). Returns 0, or -1 with
// no mesh or no triangles.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2187F8, AddMeshTriangles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t builder = arg(ctx, 0), mesh = arg(ctx, 1);
    const Frame frame(ctx, 0x110);
    const int saves[9][2] = {{20, 0xC0}, {16, 0x100}, {17, 0xF0}, {18, 0xE0}, {19, 0xD0}, {21, 0xB0}, {22, 0xA0}, {23, 0x90}, {30, 0x80}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x70), reg64(ctx, 31));

    const uint32_t count = mesh != 0 ? g.ld16(mesh + 0x84u) : 0u;
    if (count == 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    g.st32(0x5C02B8u, g.ld32(0x5C02B8u) + count);
    const uint32_t verts = g.ld32(mesh + 8u);
    uint32_t tri = g.ld32(mesh + 4u);
    const uint32_t corner[3] = {frame.at(0), frame.at(0x10), frame.at(0x20)};
    g.st32(frame.at(0x60), corner[1]);
    // 12-byte copy as the game does it (8 bytes, then a word)
    const auto copy12 = [&](uint32_t to, uint32_t from) {
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8u, g.ld32(from + 8u));
    };
    for (uint32_t n = count; n != 0; --n, tri += 8u)
    {
        // the corners in the order 0, 2, 1
        const uint32_t order[3] = {0u, 4u, 2u};
        for (int k = 0; k < 3; ++k)
        {
            const uint32_t product = g.ld16(tri + order[k]) * 12u;
            ctx->lo = sext(product);
            ctx->hi = 0;
            copy12(corner[k], verts + product);
        }
        uint32_t id[3];
        for (int k = 0; k < 3; ++k)
            id[k] = call(rdram, ctx, runtime, 0x219BB0u, {g.ld32(builder + 4u), corner[k]}); // FindOrAddVertex
        for (int k = 0; k < 3; ++k)
        {
            const uint32_t at = call(rdram, ctx, runtime, 0x21AD10u, {g.ld32(builder + 4u), id[k]}); // AddScaled16
            copy12(corner[k], at);
        }
        const uint32_t record = call(rdram, ctx, runtime, 0x21B2D8u, {}); // Alloc5_5C02C0
        for (int k = 0; k < 3; ++k)
            call(rdram, ctx, runtime, 0x21AE20u, {record, corner[k], id[k]}); // AddRecordToRing
        g.st32(record + 0x14u, g.ld32(builder + 0x18u) | (static_cast<uint32_t>(g.ld16(tri + 6u)) << 8));
        if (call(rdram, ctx, runtime, 0x219D08u, {record, g.ld32(builder)}) == 0)
            call(rdram, ctx, runtime, 0x21AFA8u, {g.ld32(builder + 8u), record}); // PushFrontC
        else
            call(rdram, ctx, runtime, 0x21B318u, {record}); // free it
    }
    ret(ctx, 0u);
}
