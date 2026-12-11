// 0x28BD70 ShapesBuildGeometry(object): builds one geometry (stored at object +8) from the object's shapes (object
// +0: an array {items, count}, 12-byte entries {flags +0, point sets +4, paint +8}).
//   0x25B3B0 is asked for two words (into the frame, not used). A 0x18-byte record per shape comes from
//   RwEngineInstance +0x108 (hint 0x30190): {ring tail +0, triangles +4, vertices +8, indices +0xC, flags +0x10,
//   paint +0x14}. Each of the shape's point sets {points +0, count +4, closed +8, owned +0xC, offset +0x10, next
//   +0x14} becomes a path (0x288A28): an owned set hands its points over (the path's own array goes through
//   0x24A4C8), else it is flattened into the path (0x288120). The path takes the set's offset and joins the
//   record's ring after the tail. A filled shape (flags bit 0) skips open sets (+8 == 0) and counts n vertices and
//   n - 3 triangles (3 indices each); a stroked one 2n vertices and 2n - 2 triangles.
//   Unless the records are missing, the geometry is made (0x256948 with the totals and format 0x6F), each shape
//   with a ring is filled (0x28F428) or stroked (0x28FE18) into it from the ring's first path, its bounding sphere
//   (0x2560E0) copied to morph target 0's +4 and the geometry unlocked (0x256670). Then each ring is broken and
//   freed (0x288A98; paths that took a set's points first forget them) and the records go back (+0x10C).
// Returns the geometry. f0 ends as the last offset copied (or a callee's); a0-a3 are kept as the game leaves them at the calls (fake callees in the kit hash them).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x28BD70, ShapesBuildGeometry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xF0); // the game's stack frame: the totals +0 .. +0x10, the counts the builders add to +0x38 / +0x3C
    constexpr uint32_t kEngine = 0x730FC8u;
    const uint32_t object = arg(ctx, 0);
    auto at = [&](uint32_t offset) { return stackFrame.at(offset); };
    g.st32(at(0x40), object);
    call(rdram, ctx, runtime, 0x25B3B0u, {at(0x30), at(0x34)});
    const uint32_t count = call(rdram, ctx, runtime, 0x24A530u, {g.ld32(object)});
    g.st32(at(0x44), count);
    const uint32_t entries = call(rdram, ctx, runtime, 0x24A4A8u, {g.ld32(object)});
    const uint32_t end = entries + count * 12u;
    g.st32(at(0x48), end);
    setReg(ctx, 6, end);
    const uint32_t records = call(rdram, ctx, runtime, g.ld32(kEngine + 0x108u), {count * 0x18u, 0x30190u});
    g.st32(at(0), records);
    g.st32(at(4), count);
    g.st32(at(0xC), 0);
    g.st32(at(0x10), 0);
    g.st32(at(8), 0);

    // the shapes' rings of paths and their counts
    uint32_t index = 0;
    for (uint32_t entry = entries; entry != end; entry += 12u, ++index)
    {
        const uint32_t record = records + index * 0x18u;
        uint32_t set = g.ld32(entry + 4u);
        g.st32(record + 8u, 0);
        g.st32(record + 4u, 0);
        g.st32(record + 0xCu, 0);
        g.st32(record + 0x14u, g.ld32(entry + 8u));
        const uint32_t flags = g.ld32(entry);
        g.st32(record + 0x10u, flags);
        g.st32(record, 0);
        setReg(ctx, 4, g.ld32(entry));
        const bool fill = (g.ld32(entry) & 1u) != 0;
        for (; set != 0; set = g.ld32(set + 0x14u))
        {
            if (fill && g.ld32(set + 8u) == 0)
                continue;
            const uint32_t path = call(rdram, ctx, runtime, 0x288A28u, {});
            uint32_t n;
            if (g.ld32(set + 0xCu) == 0)
            {
                call(rdram, ctx, runtime, 0x288120u, {path, set});
                n = g.ld32(path + 4u);
                setReg(ctx, 7, n);
                if (n == 0xFFFFFFFFu)
                    n = call(rdram, ctx, runtime, 0x24A530u, {g.ld32(path)});
            }
            else
            {
                call(rdram, ctx, runtime, 0x24A4C8u, {g.ld32(path)});
                g.st32(path + 4u, g.ld32(set + 4u));
                g.st32(path, g.ld32(set));
                g.st32(path + 0xCu, 0);
                g.st32(path + 8u, g.ld32(set + 8u));
                n = g.ld32(set + 4u);
                setReg(ctx, 7, n);
                if (n == 0xFFFFFFFFu)
                    n = call(rdram, ctx, runtime, 0x24A530u, {g.ld32(set)});
            }
            const uint32_t vertices = fill ? n : n * 2u, triangles = vertices - (fill ? 3u : 2u);
            const uint32_t indices = triangles * 3u;
            const uint32_t offset = g.ld32(set + 0x10u); // through f0 (lwc1 / swc1), which keeps it
            std::memcpy(&ctx->f[0], &offset, 4);
            g.st32(path + 0x10u, offset);
            const uint32_t newVertices = g.ld32(record + 8u) + vertices;
            const uint32_t newIndices = g.ld32(record + 0xCu) + indices;
            const uint32_t newTriangles = g.ld32(record + 4u) - (fill ? 3u : 2u) + vertices;
            const uint32_t tail = g.ld32(record);
            g.st32(record + 8u, newVertices);
            g.st32(record + 4u, newTriangles);
            g.st32(record + 0xCu, newIndices);
            if (tail == 0)
                g.st32(path + 0x14u, path);
            else
            {
                g.st32(path + 0x14u, g.ld32(tail + 0x14u));
                g.st32(g.ld32(record) + 0x14u, path);
            }
            g.st32(record, path);
            setReg(ctx, 4, indices);
            setReg(ctx, 5, newVertices);
            setReg(ctx, 6, fill ? record : newIndices);
            setReg(ctx, 7, vertices);
        }
        // the totals
        const uint32_t vertices = g.ld32(at(0xC)) + g.ld32(record + 8u);
        g.st32(at(0xC), vertices);
        const uint32_t triangles = g.ld32(at(8)) + g.ld32(record + 4u);
        g.st32(at(8), triangles);
        const uint32_t indices = g.ld32(at(0x10)) + g.ld32(record + 0xCu);
        g.st32(at(0x10), indices);
        setReg(ctx, 4, triangles);
        setReg(ctx, 5, indices);
        setReg(ctx, 6, record);
    }

    // the geometry
    uint32_t geometry = 0;
    if (g.ld32(at(0)) != 0)
    {
        geometry = call(rdram, ctx, runtime, 0x256948u, {g.ld32(at(0xC)), g.ld32(at(8)), 0x6Fu});
        g.st32(at(0x38), 0);
        g.st32(at(0x3C), 0);
        const uint32_t shapes = g.ld32(at(0x44));
        for (uint32_t i = 0; i < shapes; ++i)
        {
            const uint32_t record = records + i * 0x18u;
            const uint32_t tail = g.ld32(record);
            if (tail != 0)
            {
                const uint32_t builder = (g.ld32(record + 0x10u) & 1u) ? 0x28F428u : 0x28FE18u;
                call(rdram, ctx, runtime, builder,
                     {g.ld32(tail + 0x14u), g.ld32(record + 0x14u), geometry, at(0x38), at(0x3C)});
            }
            // the game's loop is unrolled by four: the last of the first count % 4 shapes leaves a2 = the count
            if (i + 1u == (shapes & 3u))
                setReg(ctx, 6, shapes);
        }
        if (geometry != 0)
        {
            const uint32_t morphTarget = g.ld32(geometry + 0x5Cu);
            call(rdram, ctx, runtime, 0x2560E0u, {morphTarget, at(0x20)});
            const uint64_t low = g.ld64(at(0x20)), high = g.ld64(at(0x28));
            setReg64(ctx, 5, low);
            setReg64(ctx, 6, high);
            for (uint32_t i = 0; i < 8u; ++i)
                g.st8(morphTarget + 4u + i, static_cast<uint8_t>(low >> (8u * i)));
            for (uint32_t i = 0; i < 8u; ++i)
                g.st8(morphTarget + 0xCu + i, static_cast<uint8_t>(high >> (8u * i)));
            call(rdram, ctx, runtime, 0x256670u, {geometry});
        }
        else
            setReg(ctx, 5, at(0x20));
    }

    // break and free the rings, then the records
    if (g.ld32(at(0)) != 0)
    {
        for (uint32_t i = 0; i < g.ld32(at(4)); ++i)
        {
            const uint32_t record = records + i * 0x18u;
            const uint32_t head = g.ld32(g.ld32(record) + 0x14u);
            uint32_t path = head;
            do
            {
                if (g.ld32(path + 0xCu) == 0)
                    g.st32(path, 0);
                path = g.ld32(path + 0x14u);
            } while (path != g.ld32(g.ld32(record) + 0x14u));
            g.st32(g.ld32(record) + 0x14u, 0);
            call(rdram, ctx, runtime, 0x288A98u, {path});
        }
        setReg(ctx, 5, 0x730000u);
        call(rdram, ctx, runtime, g.ld32(kEngine + 0x10Cu), {g.ld32(at(0))});
    }
    g.st32(g.ld32(at(0x40)) + 8u, geometry);
    return ret(ctx, geometry);
}
