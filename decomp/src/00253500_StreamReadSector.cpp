// 0x253500 StreamReadSector(stream, heap, ctxRec, flags): reads a world sector (chunk 1, version 0x35000..0x37002,
// then a 0x2C-byte header {material base u16 +0, triangles +4, vertices +8, bounding box +0xC/+0x18 (12 bytes
// each)}) into a block of the size at 0x5C1280 from 0x2534F0(heap, size): kind -1, the boxes at +0x6C / +0x60,
// the counts as halfwords +0x80 / +0x84 / +0x82, the 0x20 bytes at +0x10 cleared (texture coordinate set
// pointers), two empty lists at +0x38 / +0x40. Unless the world (ctxRec+8) has 0x1000000 (native data): the
// vertices (12 bytes each, +8, 0x249EA8), the normals (flags 0x10, 4 bytes each, +0xC) and the prelit colours
// (flags 8, 4 bytes each, +0x30) via 0x24D518, one texture coordinate set per ctxRec+0x20 (8 bytes a vertex),
// the triangles (8 bytes each, +4, 0x249E58; before version 0x36002 each one's halfwords are rotated left). Then
// the plugins (0x24E560 / 0x24DC20 on 0x5C1280; the words at 0x6B3FA0 / 0x6B3FA4 cleared between) and, when the
// word at gp-0x70D0 is set, 0x24DDB0(0x5C1280, it, sector, the word at gp-0x70CC). Returns the sector, or 0: a
// failed allocation reports 0x80000013, a bad version 0x80000004; after the block exists it is destroyed with
// 0x25BC40 (bit 0 of ctxRec+3) or 0x25BD50.
// 0x110-byte frame: header +0, error records +0x30 / +0x40, a triangle +0x50, version +0x60, ra +0x70,
// fp +0x80, s7..s0 +0x90..+0x100.
#include "ps2x_decomp.h"
#include <tuple>

PS2X_DECOMP(0x253500, StreamReadSector, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    const uint64_t stream = reg64(ctx, 4), heap = reg64(ctx, 5), rec64 = reg64(ctx, 6), flags = reg64(ctx, 7);
    const uint32_t rec = static_cast<uint32_t>(rec64);
    Frame f(ctx, 0x110);
    const uint32_t sp = f.at(0);
    uint64_t s[16], fpSave[2]; // s0-s7, fp
    std::memcpy(s, &ctx->r[16], sizeof s);
    std::memcpy(fpSave, &ctx->r[30], sizeof fpSave);
    for (int i = 0; i < 8; ++i)
    {
        g.st64(f.at(0x100u - 0x10u * i), s[2 * i]);
        g.st64(f.at(0x108u - 0x10u * i), s[2 * i + 1]);
    }
    g.st64(f.at(0x80u), fpSave[0]);
    g.st64(f.at(0x88u), fpSave[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x70u), ra);
    const auto finish = [&](uint64_t result) {
        std::memcpy(&ctx->r[16], s, sizeof s);
        std::memcpy(&ctx->r[30], fpSave, sizeof fpSave);
        setReg64(ctx, 31, ra);
        setReg64(ctx, 2, result);
        retVoid(ctx);
    };
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const auto report = [&](uint32_t record, uint32_t code) {
        g.st32(record, 2);
        setReg(ctx, 4, code);
        fn(0x24A120u);
        g.st32(record + 4u, reg(ctx, 2));
        setReg(ctx, 4, record);
        fn(0x24A068u);
    };
    const auto alloc = [&](uint32_t size) {
        setReg64(ctx, 4, heap);
        setReg(ctx, 5, size);
        return fn(0x2534F0u);
    };
    const auto noMemory = [&](uint32_t record, uint32_t size) { // 0x80000013 with the size still in a1
        setReg(ctx, 5, size);
        report(record, 0x80000013u);
    };
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, 1);
    setReg(ctx, 6, 0);
    setReg(ctx, 7, sp + 0x60u);
    if (fn(0x249C28u) == 0)
    {
        setReg(ctx, 3, g.ld32(sp + 0x60u));
        return finish(0);
    }
    if (g.ld32(sp + 0x60u) - 0x35000u >= 0x2003u)
    {
        report(sp + 0x30u, 0x80000004u);
        return finish(0);
    }
    setReg64(ctx, 4, stream);
    setReg(ctx, 5, sp);
    setReg(ctx, 6, 0x2C);
    if (fn(0x24D518u) != 0x2C)
    {
        setReg(ctx, 3, 0x2C);
        return finish(0);
    }
    const uint64_t sec64 = alloc(g.ld32(0x5C1280u));
    const uint32_t sec = static_cast<uint32_t>(sec64);
    if (sec64 == 0)
    {
        noMemory(sp + 0x30u, g.ld32(0x5C1280u));
        return finish(0);
    }
    // the header
    g.st32(sec, 0xFFFFFFFFu);
    for (uint32_t b = 0; b < 8; ++b)
        g.st8(sec + 0x6Cu + b, g.ld8(sp + 0xCu + b));
    g.st32(sec + 0x74u, g.ld32(sp + 0x14u));
    for (uint32_t b = 0; b < 8; ++b)
        g.st8(sec + 0x60u + b, g.ld8(sp + 0x18u + b));
    g.st32(sec + 0x68u, g.ld32(sp + 0x20u));
    g.st16(sec + 0x80u, g.ld16(sp));
    g.st16(sec + 0x84u, g.ld16(sp + 4u));
    g.st32(sec + 4u, 0);
    g.st32(sec + 8u, 0);
    g.st32(sec + 0x30u, 0);
    g.st32(sec + 0xCu, 0);
    g.st16(sec + 0x82u, g.ld16(sp + 8u));
    setReg(ctx, 4, sec + 0x10u);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0x20);
    fn(0x3124F4u); // memset(+0x10, 0, 0x20)
    g.st32(sec + 0x3Cu, sec + 0x38u);
    g.st32(sec + 0x44u, sec + 0x40u);
    g.st32(sec + 0x7Cu, 0);
    g.st32(sec + 0x34u, 0);
    g.st32(sec + 0x78u, 0);
    g.st32(sec + 0x38u, sec + 0x38u);
    g.st32(sec + 0x40u, sec + 0x40u);
    bool ok = true; // s4
    // the delay-slot values the failure path still holds
    const auto destroy = [&]() {
        const uint32_t keep = g.ld8(rec + 3u) & 1u;
        setReg(ctx, 2, keep);
        setReg64(ctx, 4, sec64);
        fn(keep ? 0x25BC40u : 0x25BD50u);
        finish(0);
    };
    if ((g.ld32(rec + 8u) & 0x1000000u) == 0)
    {
        const uint32_t vertices = g.ld32(sp + 8u);
        if (vertices != 0)
        {
            // the vertices
            const int64_t bytes = static_cast<int64_t>(static_cast<int32_t>(vertices)) * 0xC;
            const uint32_t size = static_cast<uint32_t>(bytes);
            ctx->lo = sx(size);
            ctx->hi = sx(static_cast<uint32_t>(static_cast<uint64_t>(bytes) >> 32));
            const uint32_t v = static_cast<uint32_t>(alloc(size));
            g.st32(sec + 8u, v);
            if (v == 0)
            {
                noMemory(sp + 0x30u, size);
                ok = false;
            }
            setReg(ctx, 6, size);
            if (!ok)
                return destroy();
            setReg64(ctx, 4, stream);
            setReg(ctx, 5, g.ld32(sec + 8u));
            if (fn(0x249EA8u) == 0)
                return destroy();
            // the normals, then the prelit colours (4 bytes a vertex, read whole)
            for (const auto [bit, field, whole] : {std::tuple{0x10u, 0xCu, true}, std::tuple{8u, 0x30u, false}})
            {
                setReg(ctx, 2, g.ld32(sp + 8u));
                if ((flags & bit) == 0)
                    continue;
                const uint32_t n = g.ld32(sp + 8u) << 2;
                const uint32_t p = static_cast<uint32_t>(alloc(n));
                g.st32(sec + field, p);
                if (p == 0)
                {
                    noMemory(sp + 0x40u, n);
                    ok = false;
                }
                if (!ok)
                {
                    if (!whole)
                        setReg(ctx, 6, n);
                    else
                        setReg64(ctx, 4, stream);
                    return destroy();
                }
                setReg64(ctx, 4, stream);
                setReg(ctx, 5, g.ld32(sec + field));
                setReg(ctx, 6, n);
                const uint64_t got = fn(0x24D518u);
                if (whole ? got != sx(n) : got == 0)
                    return destroy();
            }
            // the texture coordinate sets
            const int32_t sets = static_cast<int32_t>(g.ld32(rec + 0x20u));
            if (sets > 0)
            {
                const uint32_t n = static_cast<uint32_t>(g.ld16(sec + 0x82u)) << 3;
                uint32_t slot = sec + 0x10u;
                int32_t k = 0;
                do
                {
                    const uint64_t p = alloc(n);
                    g.st32(slot, static_cast<uint32_t>(p));
                    if (p == 0)
                    {
                        g.st32(sp + 0x40u, 2);
                        setReg(ctx, 5, n);
                        setReg(ctx, 4, 0x80000013u);
                        fn(0x24A120u);
                        g.st32(sp + 0x44u, reg(ctx, 2));
                        setReg(ctx, 4, sp + 0x40u);
                        fn(0x24A068u);
                        ok = false;
                        break;
                    }
                    setReg64(ctx, 4, stream);
                    setReg64(ctx, 5, p);
                    setReg(ctx, 6, n);
                    if (fn(0x249EA8u) == 0)
                    {
                        ok = false;
                        break;
                    }
                    ++k;
                    slot += 4u;
                } while (k < static_cast<int32_t>(g.ld32(rec + 0x20u)));
            }
        }
        else
            setReg(ctx, 2, 0xC);
        // the triangles
        const uint32_t tris = g.ld32(sp + 4u);
        setReg(ctx, 5, tris);
        if (!ok)
            return destroy();
        if (tris != 0)
        {
            const uint32_t size = tris << 3;
            const uint32_t t = static_cast<uint32_t>(alloc(size));
            g.st32(sec + 4u, t);
            if (t == 0)
            {
                noMemory(sp + 0x30u, size);
                setReg(ctx, 6, size);
                return destroy();
            }
            setReg64(ctx, 4, stream);
            setReg(ctx, 5, g.ld32(sec + 4u));
            setReg(ctx, 6, size);
            if (fn(0x249E58u) == 0)
            {
                setReg(ctx, 3, g.ld32(sp + 0x60u));
                return destroy();
            }
            // older streams: each triangle's halfwords rotated left by one
            if (g.ld32(sp + 0x60u) <= 0x36001u && static_cast<int32_t>(g.ld32(sp + 4u)) > 0)
            {
                int32_t k = 0;
                do
                {
                    const uint32_t off = static_cast<uint32_t>(k) << 3;
                    ++k;
                    const uint32_t tri = g.ld32(sec + 4u) + off;
                    for (uint32_t b = 0; b < 8; ++b)
                        g.st8(sp + 0x50u + b, g.ld8(tri + b));
                    setReg64(ctx, 7, g.ld64(sp + 0x50u));
                    g.st16(g.ld32(sec + 4u) + off, g.ld16(sp + 0x52u));
                    g.st16(g.ld32(sec + 4u) + off + 2u, g.ld16(sp + 0x54u));
                    g.st16(g.ld32(sec + 4u) + off + 4u, g.ld16(sp + 0x56u));
                    g.st16(g.ld32(sec + 4u) + off + 6u, g.ld16(sp + 0x50u));
                    setReg(ctx, 5, g.ld32(sec + 4u) + off);
                    setReg(ctx, 4, g.ld32(sec + 4u));
                    setReg(ctx, 3, g.ld16(sp + 0x50u));
                } while (k < static_cast<int32_t>(g.ld32(sp + 4u)));
            }
        }
    }
    // the plugins
    setReg(ctx, 7, 0x5C0000u);
    setReg(ctx, 4, 0x5C1280u);
    setReg64(ctx, 5, sec64);
    fn(0x24E560u);
    g.st32(0x6B3FA0u, 0);
    g.st32(0x6B3FA4u, 0);
    setReg(ctx, 1, 0x6B0000u);
    setReg(ctx, 4, 0x5C1280u);
    setReg64(ctx, 5, stream);
    setReg64(ctx, 6, sec64);
    const uint64_t pluginsOk = fn(0x24DC20u);
    const uint32_t gp = reg(ctx, 28);
    const uint32_t hook = g.ld32(gp - 0x70D0u);
    setReg(ctx, 5, hook);
    if (pluginsOk == 0)
        return destroy();
    setReg(ctx, 7, g.ld32(gp - 0x70CCu));
    if (hook == 0)
        return finish(sec64);
    setReg(ctx, 4, 0x5C1280u);
    setReg64(ctx, 6, sec64);
    fn(0x24DDB0u);
    finish(sec64);
}
