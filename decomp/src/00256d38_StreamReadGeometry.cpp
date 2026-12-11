// 0x256D38 StreamReadGeometry(stream): reads a geometry (chunk 1, version 0x35000..0x37002): a 0x10-byte header
// {flags, triangles, vertices, morph targets}; the geometry from 0x256948(vertices, triangles, flags); more morph
// targets with 0x256250(geo, n-1). Unless flags +8 of the geometry has 0x1000000 (native data): the prelit colours
// (4 bytes a vertex, to +0x30, when header bit 3), the texture coordinate sets (+0x1C of them, 8 bytes a vertex, to
// +0x34.. via 0x249EA8), the triangles (8 bytes each to +0x2C, then each halfword pair swapped). Then each morph
// target (+0x18 of them, 0x1C apart from +0x5C): 0x18 bytes {bounding sphere 16 bytes (to +4), has vertices,
// has normals}, the vertices (12 bytes each) to +0x14 and the normals (12 bytes each) to +0x18; when the target has
// both they come as one 0x18-byte-a-vertex read to +0x14. Then the extension chunk 8: 0x2583C0(stream, geo+0x20),
// the plugin data 0x24DC20(0x5C1210, stream, geo) and 0x256670(geo). Returns the geometry, or 0 (a bad version
// reports error 0x80000004; a failure after the geometry exists destroys it with 0x256C20, except a missing chunk 8).
// 0xE0-byte frame: header +0, error record +0x10, target data +0x20, version +0x40, ra +0x50, s7..s0 +0x60..+0xD0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x256D38, StreamReadGeometry, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint64_t stream = reg64(ctx, 4);
    Frame f(ctx, 0xE0);
    const uint32_t sp = f.at(0);
    uint64_t s[16]; // s0-s7
    std::memcpy(s, &ctx->r[16], sizeof s);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0xD0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xD8u - 0x10u * i), s[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x50u), ra);
    const uint32_t version = sp + 0x40u;
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], s, sizeof s);
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const auto versionOk = [&]() {
        const bool good = g.ld32(version) - 0x35000u < 0x2003u;
        setReg(ctx, 3, good ? 1u : 0u);
        return good;
    };
    const auto report = [&]() {
        g.st32(sp + 0x10u, 2);
        setReg(ctx, 4, 0x80000004u);
        call(rdram, ctx, runtime, 0x24A120u);
        g.st32(sp + 0x14u, reg(ctx, 2));
        setReg(ctx, 4, sp + 0x10u);
        call(rdram, ctx, runtime, 0x24A068u);
    };
    const auto read = [&](uint32_t to, uint32_t size) { // 0x24D518(stream, to, size) == size
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, to);
        setReg(ctx, 6, size);
        call(rdram, ctx, runtime, 0x24D518u);
        return reg64(ctx, 2) == sx(size);
    };
    const auto readAll = [&](uint32_t to, uint32_t size) { // 0x249EA8(stream, to, size) != 0
        setReg64(ctx, 4, stream);
        setReg(ctx, 5, to);
        setReg(ctx, 6, size);
        call(rdram, ctx, runtime, 0x249EA8u);
        return reg64(ctx, 2) != 0;
    };
    setReg(ctx, 5, 1);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, version);
    call(rdram, ctx, runtime, 0x249C28u);
    if (reg64(ctx, 2) == 0)
    {
        setReg(ctx, 3, g.ld32(version));
        return finish(0);
    }
    if (!versionOk())
    {
        report();
        return finish(0);
    }
    if (!read(sp, 0x10))
    {
        setReg(ctx, 3, 0x10);
        return finish(0);
    }
    setReg(ctx, 4, g.ld32(sp + 8u));
    setReg(ctx, 5, g.ld32(sp + 4u));
    setReg(ctx, 6, g.ld32(sp));
    call(rdram, ctx, runtime, 0x256948u);
    const uint64_t geo64 = reg64(ctx, 2);
    const uint32_t geo = static_cast<uint32_t>(geo64);
    const uint32_t targets = g.ld32(sp + 0xCu);
    setReg(ctx, 5, targets);
    if (geo64 == 0)
        return finish(0);
    const auto fail = [&]() {
        setReg64(ctx, 4, geo64);
        call(rdram, ctx, runtime, 0x256C20u);
        finish(0);
    };
    if (static_cast<int32_t>(targets) >= 2)
    {
        setReg64(ctx, 4, geo64);
        setReg(ctx, 5, targets - 1u);
        call(rdram, ctx, runtime, 0x256250u);
        if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
            return fail();
    }
    if ((g.ld32(geo + 8u) & 0x1000000u) == 0)
    {
        if (const uint32_t vertices = g.ld32(geo + 0x14u))
        {
            // prelit colours
            if ((g.ld32(sp) & 8u) != 0 && !read(g.ld32(geo + 0x30u), vertices << 2))
                return fail();
            // texture coordinate sets
            if (static_cast<int32_t>(g.ld32(geo + 0x1Cu)) > 0)
            {
                const uint32_t size = g.ld32(geo + 0x14u) << 3;
                for (int32_t k = 0; k < static_cast<int32_t>(g.ld32(geo + 0x1Cu)); ++k)
                    if (!readAll(g.ld32(geo + 0x34u + static_cast<uint32_t>(k) * 4u), size))
                        return fail();
            }
            // triangles, each halfword pair swapped
            if (const uint32_t tris = g.ld32(geo + 0x10u))
            {
                uint32_t t = g.ld32(geo + 0x2Cu);
                if (!read(t, tris << 3))
                    return fail();
                for (uint32_t k = tris; k != 0; --k, t += 8u)
                {
                    const uint16_t h0 = g.ld16(t), h1 = g.ld16(t + 2u), h2 = g.ld16(t + 4u), h3 = g.ld16(t + 6u);
                    g.st16(t, h1);
                    g.st16(t + 2u, h0);
                    g.st16(t + 4u, h3);
                    g.st16(t + 6u, h2);
                }
            }
        }
    }
    // the morph targets
    for (int32_t k = 0; k < static_cast<int32_t>(g.ld32(geo + 0x18u)); ++k)
    {
        const uint32_t mt = g.ld32(geo + 0x5Cu) + static_cast<uint32_t>(k) * 0x1Cu;
        if (!read(sp + 0x20u, 0x18))
            return fail();
        for (uint32_t b = 0; b < 16; ++b)
            g.st8(mt + 4u + b, g.ld8(sp + 0x20u + b));
        const uint32_t hasVerts = g.ld32(sp + 0x30u), hasNormals = g.ld32(sp + 0x34u);
        if (hasVerts != 0 && hasNormals != 0)
        {
            if (!readAll(g.ld32(mt + 0x14u), g.ld32(geo + 0x14u) * 0x18u))
                return fail();
            continue;
        }
        if (hasVerts != 0 && !readAll(g.ld32(mt + 0x14u), g.ld32(geo + 0x14u) * 0xCu))
            return fail();
        if (hasNormals != 0 && !readAll(g.ld32(mt + 0x18u), g.ld32(geo + 0x14u) * 0xCu))
            return fail();
    }
    // the extension chunk
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, 8);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, version);
    call(rdram, ctx, runtime, 0x249C28u);
    if (reg64(ctx, 2) == 0)
    {
        setReg(ctx, 3, g.ld32(version));
        return finish(0);
    }
    if (!versionOk())
    {
        setReg64(ctx, 4, geo64);
        call(rdram, ctx, runtime, 0x256C20u);
        report();
        return finish(0);
    }
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, geo + 0x20u);
    call(rdram, ctx, runtime, 0x2583C0u);
    if (reg64(ctx, 2) == 0)
        return fail();
    setReg(ctx, 4, 0x5C1210u);
    setReg64(ctx, 5, stream);
    setReg64(ctx, 6, geo64);
    call(rdram, ctx, runtime, 0x24DC20u);
    if (reg64(ctx, 2) == 0)
        return fail();
    setReg64(ctx, 4, geo64);
    call(rdram, ctx, runtime, 0x256670u);
    if (reg64(ctx, 2) != 0)
        return finish(geo64);
    fail();
}
