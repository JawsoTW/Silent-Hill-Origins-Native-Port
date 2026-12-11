// 0x256948 GeometryCreate256948(numVertices, numTriangles, format) (RenderWare's RpGeometryCreate): vertices over
// 0xFFFF report error 2 / 6 (0x24A120, 0x24A068) and return NULL (negative counts return NULL quietly). The number
// of texture coordinate sets comes from format bits 16-23, else 2 for flag 0x80, else flag 4's bit; the flags
// byte keeps bit 4 (one set) or 0x80 (more) to match. One block is allocated (0x730FC8 +0x108, hint 0x3000F) of
// the plugin size at 0x5C1210 plus, unless the format says native (0x1000000), room for the prelit colours
// (4 bytes per vertex with flag 8), the texture coordinates (8 per vertex per set) and the triangles (8 each).
// After the extension init (0x258158 at +0x20; failure returns NULL, leaking the block) the header is filled:
// type 8, ref count 1 (+0xE), counts +0x10 / +0x14, sets +0x1C, format +8, coordinate pointers +0x34.., colours
// +0x30, triangles +0x2C with each triangle's material (+6) 0xFFFF. 0x256498 then builds the morph target; if it
// fails, the extensions are torn down (0x2580C8) and the block freed (0x730FC8 +0x10C), else the plugin
// constructors run (0x24E560 with 0x5C1210) and the geometry is returned.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x256948, GeometryCreate256948, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xB0);
    static const uint32_t kAt[8] = {0xA0, 0x90, 0x80, 0x70, 0x60, 0x50, 0x40, 0x30}; // s0-s7
    for (int i = 0; i < 8; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        for (int i = 0; i < 8; ++i)
            std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
        std::memcpy(&ctx->r[30], &rdram[frame.at(0x20)], 16);
        ret(ctx, v0);
    };
    const uint32_t sp = frame.at(0);
    const int64_t vertices64 = static_cast<int64_t>(reg64(ctx, 4));
    const int64_t triangles64 = static_cast<int64_t>(reg64(ctx, 5));
    const uint32_t vertices = static_cast<uint32_t>(vertices64), triangles = static_cast<uint32_t>(triangles64);
    const uint32_t format = reg(ctx, 6);

    if (static_cast<uint64_t>(vertices64) > 0xFFFFu || triangles64 < 0)
    {
        if (vertices64 >= 0 && vertices64 > 0xFFFF) // too many vertices: error 2 (6)
        {
            g.st32(sp, 2);
            g.st32(sp + 4u, call(rdram, ctx, runtime, 0x24A120u, {6u}));
            call(rdram, ctx, runtime, 0x24A068u, {sp});
        }
        return finish(0);
    }

    const uint32_t plugins = 0x5C1210u; // the geometry plugin registry; its +0 is the plugin-extended size
    uint32_t size = g.ld32(plugins);
    uint32_t sets;
    if ((format & 0xFF0000u) != 0)
        sets = (format & 0xFF0000u) >> 16;
    else if (format & 0x80u)
        sets = 2;
    else
        sets = (format >> 2) & 1u;
    uint32_t flags = (format & 0xFFu) & 0xFF7Bu;
    if (sets == 1)
        flags |= 4u;
    else if (sets >= 2)
        flags |= 0x80u;
    const bool native = (format & 0x1000000u) != 0;
    if (!native)
    {
        if (flags & 8u)
            size += vertices << 2;
        if (sets != 0)
            size += vertices * (sets << 3);
        size += triangles << 3;
    }
    const uint32_t geometry = call(rdram, ctx, runtime, g.ld32(0x730FC8u + 0x108u), {size, 0x3000Fu});
    if (geometry == 0)
        return finish(0);
    const uint32_t extensions = geometry + 0x20u;
    if (call(rdram, ctx, runtime, 0x258158u, {extensions}) == 0)
        return finish(0);
    g.st32(geometry + 0x5Cu, 0);
    g.st32(geometry + 0x18u, 0);
    g.st8(geometry + 0u, 8);
    g.st8(geometry + 1u, 0);
    g.st8(geometry + 2u, 0);
    g.st8(geometry + 3u, 0);
    g.st32(geometry + 4u, 0);
    g.st32(geometry + 0x58u, 0);
    g.st16(geometry + 0xCu, 0);
    g.st32(geometry + 0x54u, 0);
    g.st32(geometry + 0x1Cu, sets);
    g.st16(geometry + 0xEu, 1);
    uint32_t coords = geometry + 0x34u;
    call(rdram, ctx, runtime, 0x3124F4u, {coords, 0u, 0x20u});
    g.st32(geometry + 0x30u, 0);
    g.st32(geometry + 8u, flags | (format & 0xF000000u));
    g.st32(geometry + 0x2Cu, 0);
    g.st32(geometry + 0x10u, triangles);
    g.st32(geometry + 0x14u, vertices);
    if (!native) // the arrays follow the plugin data in the same block
    {
        uint32_t at = geometry + g.ld32(plugins);
        if ((flags & 8u) && vertices != 0)
        {
            g.st32(geometry + 0x30u, at);
            at += vertices << 2;
        }
        if (sets != 0 && vertices != 0)
            for (uint32_t i = 0; i < sets; ++i)
            {
                g.st32(coords, at);
                at += vertices << 3;
                coords += 4u;
            }
        if (triangles != 0)
        {
            g.st32(geometry + 0x2Cu, at);
            if (triangles64 > 0)
                setReg(ctx, 6, 0xFFFFu); // the game keeps the 0xFFFF in a2 (seen by the next call)
            for (int64_t i = 0; i < triangles64; ++i) // slt on the whole register
                g.st16(static_cast<uint32_t>(i) * 8u + g.ld32(geometry + 0x2Cu) + 6u, 0xFFFFu);
        }
    }
    if (static_cast<int32_t>(call(rdram, ctx, runtime, 0x256498u, {geometry})) < 0)
    {
        call(rdram, ctx, runtime, 0x2580C8u, {extensions});
        call(rdram, ctx, runtime, g.ld32(0x730FC8u + 0x10Cu), {geometry});
        return finish(0);
    }
    call(rdram, ctx, runtime, 0x24E560u, {plugins, geometry});
    finish(geometry);
}
