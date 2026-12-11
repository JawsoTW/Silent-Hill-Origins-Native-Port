// 0x25AD00 BuildTriStripMesh(geometry, stripArg, joinArg): builds a geometry's triangle-strip mesh. The triangles
// (geometry+8, 0x14 each, count +4) are sorted by material (+8) through pointers (0x315650 with 0x259070) and cut
// into runs of one material {start/count, material} (0xC each). Each run's triangles are copied out and handed to
// the stripifier 0x259DC8(tris, count, &strips, stripArg) and 0x25A8E0(&strips, joinArg); each resulting strip
// {indices +0, length +4, next +0xC} becomes a record {indices (following it), length, material} (the strip nodes
// themselves are freed, then returned to the free list 0x24C310 made for them). Last the mesh: 0x2586E8(0x10 +
// 0xC per strip + 2 per index) {1, strip count (u16), the engine counter (u16, then +1), total indices, 0}, then
// the strip headers and their indices. Memory comes from the engine's allocator (0x730FC8+0x108, flags 0x10502 /
// 0x1010502) and goes back with its free (+0x10C). Returns the mesh, or 0 when the first allocation fails.
// 0xC0-byte frame: the strip list +0, the arguments +4 / +8, the sorted pointers +0xC, the strip count +0x10, the
// strip records +0x14, ra +0x20, fp +0x30, s7..s0 +0x40..+0xB0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25AD00, BuildTriStripMesh, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint32_t geo = reg(ctx, 4);
    Frame f(ctx, 0xC0);
    const uint32_t sp = f.at(0);
    uint64_t s[16], fpSave[2]; // s0-s7, fp
    std::memcpy(s, &ctx->r[16], sizeof s);
    std::memcpy(fpSave, &ctx->r[30], sizeof fpSave);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0xB0u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0xB8u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x30u), fpSave[0]);
    g.st64(f.at(0x38u), fpSave[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x20u), ra);
    g.st32(sp + 4u, reg(ctx, 5));
    g.st32(sp + 8u, reg(ctx, 6));
    g.st32(sp + 0x10u, 0);
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], s, sizeof s);
        std::memcpy(&ctx->r[30], fpSave, sizeof fpSave);
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const uint32_t engine = 0x730FC8u;
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const auto alloc = [&](uint32_t size, uint32_t flags) {
        setReg(ctx, 4, size);
        setReg(ctx, 5, flags);
        return static_cast<uint32_t>(fn(g.ld32(engine + 0x108u)));
    };
    const auto release = [&](uint32_t p) {
        setReg(ctx, 4, p);
        fn(g.ld32(engine + 0x10Cu));
    };
    const auto slot = [&]() { return engine + g.ld32(0x6B41A8u); }; // the engine's per-module block
    // the triangle pointers, sorted by material
    const uint32_t sorted = alloc(g.ld32(geo + 4u) << 2, 0x10502u);
    g.st32(sp + 0xCu, sorted);
    if (reg64(ctx, 2) == 0)
        return finish(0);
    for (uint32_t i = 0; i < g.ld32(geo + 4u); ++i)
        g.st32(sorted + i * 4u, g.ld32(geo + 8u) + i * 0x14u);
    setReg(ctx, 4, sorted);
    setReg(ctx, 5, g.ld32(geo + 4u));
    setReg(ctx, 6, 4);
    setReg(ctx, 7, 0x259070u);
    fn(0x315650u);
    // the runs of one material
    uint32_t runs = 1; // s7
    const uint32_t n = g.ld32(geo + 4u);
    setReg(ctx, 8, 0x730000u);
    if (n >= 2)
    {
        uint32_t mat = g.ld32(g.ld32(sorted) + 8u);
        setReg(ctx, 7, sorted);
        for (uint32_t i = 1; i < n; ++i)
        {
            const uint32_t m = g.ld32(g.ld32(sorted + i * 4u) + 8u);
            if (m != mat)
            {
                mat = m;
                ++runs;
            }
        }
    }
    const uint32_t records = alloc(runs << 2, 0x1010502u);
    g.st32(sp + 0x14u, records);
    const uint64_t runBytes = static_cast<uint64_t>(runs) * 0xCu;
    ctx->lo = sx(static_cast<uint32_t>(runBytes));
    ctx->hi = 0;
    const uint32_t runList = alloc(static_cast<uint32_t>(runBytes), 0x10502u); // s6
    runs = 1;
    g.st32(runList + 4u, 0);
    g.st32(runList + 8u, g.ld32(g.ld32(sorted) + 8u));
    g.st32(runList, 0);
    if (g.ld32(geo + 4u) >= 2)
    {
        uint32_t r = runList;
        for (uint32_t i = 0; i < g.ld32(geo + 4u) - 1u; ++i)
        {
            const uint32_t cur = g.ld32(g.ld32(sorted + i * 4u) + 8u), next = g.ld32(g.ld32(sorted + i * 4u + 4u) + 8u);
            if (cur == next)
                continue;
            ++runs;
            g.st32(r + 0x14u, next);
            g.st32(r + 0x10u, i + 1u);
            g.st32(r + 0xCu, 0);
            g.st32(r + 4u, i - (g.ld32(r + 4u) - 1u)); // the start becomes the count
            r += 0xCu;
        }
    }
    const uint32_t last = runList + runs * 0xCu - 0xCu;
    ctx->lo = sx(runs * 0xCu);
    g.st32(last + 4u, g.ld32(geo + 4u) - g.ld32(last + 4u));
    // the free list for the strip nodes
    const uint32_t tris = g.ld32(geo + 4u);
    ctx->lo = sx(tris / 10u);
    ctx->hi = sx(tris % 10u);
    setReg(ctx, 4, 0x10);
    setReg(ctx, 5, tris / 10u + 5u);
    setReg(ctx, 6, 4);
    setReg(ctx, 7, 0x10502u);
    setReg(ctx, 8, 0xA);
    fn(0x24C310u);
    g.st32(sp, 0);
    g.st32(slot() + 4u, reg(ctx, 2));
    uint32_t src = sorted; // s5
    for (uint32_t k = 0; k < runs; ++k)
    {
        const uint32_t run = runList + k * 0xCu;
        const uint32_t count = g.ld32(run + 4u);
        ctx->lo = sx(count * 0x14u);
        const uint32_t copy = alloc(count * 0x14u, 0x10502u); // s3
        // this run's triangles, copied out
        for (uint32_t i = 0; i < g.ld32(run + 4u); ++i)
        {
            const uint32_t t = g.ld32(src);
            src += 4u;
            const uint32_t to = copy + i * 0x14u;
            const uint64_t w0 = g.ld64(t), w1 = g.ld64(t + 8u);
            const uint32_t w2 = g.ld32(t + 0x10u);
            g.st64(to, w0);
            g.st64(to + 8u, w1);
            g.st32(to + 0x10u, w2);
            setReg64(ctx, 5, w0);
            setReg64(ctx, 7, w1);
            setReg(ctx, 8, w2);
        }
        setReg(ctx, 4, copy);
        setReg(ctx, 5, g.ld32(run + 4u));
        setReg(ctx, 6, sp);
        setReg(ctx, 7, g.ld32(sp + 4u));
        fn(0x259DC8u);
        setReg(ctx, 4, sp);
        setReg(ctx, 5, g.ld32(sp + 8u));
        fn(0x25A8E0u);
        // each strip becomes a record
        for (uint32_t node = g.ld32(sp); node != 0; node = g.ld32(node + 0xCu))
        {
            const uint32_t rec = alloc((g.ld32(node + 4u) << 1) + 0xCu, 0x10502u);
            const uint32_t total = g.ld32(sp + 0x10u);
            g.st32(rec + 8u, g.ld32(run + 8u));
            g.st32(rec, rec + 0xCu);
            g.st32(rec + 4u, g.ld32(node + 4u));
            uint32_t i = 0;
            for (; i < g.ld32(rec + 4u); ++i)
                g.st16(g.ld32(rec) + i * 2u, g.ld16(g.ld32(node) + i * 2u));
            setReg(ctx, 5, g.ld32(sp + 0x14u));
            setReg(ctx, 6, i);
            setReg(ctx, 7, total << 2);
            setReg(ctx, 8, (total + 1u) & 0xFFFFu);
            g.st32(sp + 0x10u, (total + 1u) & 0xFFFFu);
            g.st32(g.ld32(sp + 0x14u) + (total << 2), rec);
        }
        // the strip nodes go back
        setReg(ctx, 7, 0x730000u);
        while (g.ld32(sp) != 0)
        {
            const uint32_t node = g.ld32(sp);
            g.st32(sp, g.ld32(node + 0xCu));
            release(g.ld32(node));
            g.st32(node, 0);
            setReg(ctx, 5, node);
            setReg(ctx, 4, g.ld32(slot() + 4u));
            fn(g.ld32(engine + 0x11Cu));
        }
        setReg(ctx, 8, engine);
        release(copy);
    }
    setReg(ctx, 9, 0x730000u);
    setReg(ctx, 4, g.ld32(slot() + 4u));
    fn(0x24C418u);
    g.st32(slot() + 4u, 0);
    // the mesh
    uint32_t indices = 0, size = 0x10u; // s5, a1
    setReg(ctx, 5, size);
    for (uint32_t i = 0; i < g.ld32(sp + 0x10u); ++i)
    {
        const uint32_t len = g.ld32(g.ld32(g.ld32(sp + 0x14u) + i * 4u) + 4u);
        indices += len;
        size += 0xCu + (len << 1);
        setReg(ctx, 6, g.ld32(sp + 0x14u) + (i + 1u) * 4u);
        setReg(ctx, 5, size);
        setReg(ctx, 3, len << 1);
        setReg(ctx, 4, i + 1u < g.ld32(sp + 0x10u) ? 1u : 0u);
    }
    setReg(ctx, 4, size);
    const uint64_t mesh64 = fn(0x2586E8u);
    const uint32_t mesh = static_cast<uint32_t>(mesh64);
    const uint32_t strips = g.ld32(sp + 0x10u);
    setReg(ctx, 5, engine);
    g.st16(mesh + 4u, static_cast<uint16_t>(strips));
    g.st32(mesh, 1);
    uint32_t header = mesh + 0x10u, data = header + strips * 0xCu;
    g.st32(mesh + 8u, indices);
    g.st16(mesh + 6u, g.ld16(slot()));
    g.st32(mesh + 0xCu, 0);
    g.st16(slot(), static_cast<uint16_t>(g.ld16(slot()) + 1u));
    setReg(ctx, 7, strips);
    for (uint32_t i = 0; i < strips; ++i)
    {
        const uint32_t at = g.ld32(sp + 0x14u) + i * 4u;
        g.st32(header, data);
        g.st32(header + 4u, g.ld32(g.ld32(at) + 4u));
        g.st32(header + 8u, g.ld32(g.ld32(at) + 8u));
        setReg(ctx, 4, data);
        setReg(ctx, 5, g.ld32(g.ld32(at)));
        setReg(ctx, 6, g.ld32(g.ld32(at) + 4u) << 1);
        fn(0x1D7F70u); // memcpy
        const uint32_t len = g.ld32(header + 4u);
        header += 0xCu;
        data += len << 1;
        release(g.ld32(at));
        g.st32(at, 0);
        setReg(ctx, 8, g.ld32(sp + 0x10u));
    }
    setReg(ctx, 9, 0x730000u);
    release(g.ld32(sp + 0xCu));
    release(g.ld32(sp + 0x14u));
    release(runList);
    finish(mesh64);
}
