// 0x25B988 BuildTriangleMeshes25B988(geometry, list, source, materials): with geometry +0x14 > 0, three scratch
// lists of that many words (engine malloc, hints 0x10006 / 0x10507 / 0x10507) collect the distinct textures,
// rasters and the materials' +8 words met; every triangle of source {+4 triangles of 4 halfwords, +0x84 count}
// is appended to list (0x2589E0) with its halfwords, its material (from materials by the 4th halfword) and its
// index in each of the three lists (found by a linear search, appended when new). The scratch lists are freed.
// Then the list is streamed (0x25B698, flag = geometry +8 bit 0): on success the result goes to source +0x78 and
// the geometry is returned; else the list is destroyed (0x258930) and 0 returned.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x25B988, BuildTriangleMeshes25B988, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xC0);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[30], 16);
    std::memcpy(mem(rdram, frame.at(0xB0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[19], 16);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    g.st32(frame.at(0x10), arg(ctx, 0));
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[17], 16);
    g.st32(frame.at(0x14), arg(ctx, 3));
    const uint32_t list = arg(ctx, 1), source = arg(ctx, 2);
    const uint32_t geometryAt = frame.at(0x10), materialsAt = frame.at(0x14);

    const uint32_t words = g.ld32(g.ld32(geometryAt) + 0x14u);
    if (words != 0)
    {
        const uint32_t bytes = words << 2;
        const uint32_t textures = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {bytes, 0x10006u});
        const uint32_t rasters = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {bytes, 0x10507u});
        const uint32_t others = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {bytes, 0x10507u});
        uint32_t textureCount = 0, rasterCount = 0, otherCount = 0; // halfword counters, as in the game
        // index of value in the first count words of at; appended there when missing
        auto findOrAdd = [&](uint32_t at, uint32_t &count, uint32_t value)
        {
            uint32_t i = 0;
            while (i < count && g.ld32(at + 4u * i) != value)
                i = (i + 1u) & 0xFFFFu;
            if (i == count)
            {
                g.st32(at + 4u * i, value);
                count = (i + 1u) & 0xFFFFu;
            }
            return i;
        };
        for (uint32_t t = 0; t < g.ld16(source + 0x84u); ++t)
        {
            const uint32_t triangle = g.ld32(source + 4u) + 8u * t;
            const uint32_t material = g.ld32(g.ld32(materialsAt) + 4u * g.ld16(triangle + 6u));
            const uint32_t texture = g.ld32(material);
            const uint32_t textureIndex = findOrAdd(textures, textureCount, texture);
            const uint32_t raster = texture != 0 ? g.ld32(texture) : 0u;
            const uint32_t rasterIndex = findOrAdd(rasters, rasterCount, raster);
            const uint32_t otherIndex = findOrAdd(others, otherCount, g.ld32(material + 8u));
            g.st32(frame.at(0), otherIndex);
            setReg(ctx, 8, g.ld16(triangle + 4u));
            setReg(ctx, 9, g.ld16(triangle + 6u));
            setReg(ctx, 10, textureIndex);
            setReg(ctx, 11, rasterIndex);
            call(rdram, ctx, runtime, 0x2589E0u, {list, material, g.ld16(triangle), g.ld16(triangle + 2u)});
        }
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {textures});
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {rasters});
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFree), {others});
    }

    const uint32_t streamed = call(rdram, ctx, runtime, 0x25B698u, {list, (g.ld32(g.ld32(geometryAt) + 8u) & 1u) ? 1u : 0u});
    if (streamed != 0)
    {
        g.st32(source + 0x78u, streamed);
        return ret(ctx, g.ld32(geometryAt));
    }
    call(rdram, ctx, runtime, 0x258930u, {list});
    return ret(ctx, 0);
}
