// 0x259DC8 StripifyTriangles(tris, count, &strips, tryAll): cuts `count` triangles (0x14 bytes each, the three
// indices first) into strips. 0x259660 builds their adjacency (a face per triangle: its triangle +0, its three
// edges +4/+8/+0xC (each with the faces either side, +4/+8), list links +0x10/+0x14, used +0x18, used while
// trying +0x1C, its count of free neighbours +0x20), and the faces are put in four buckets by that count. Two
// growing index lists come from the engine's pool (0x730FC8+0x118, their buffers (2 count + 2) * 4 bytes from
// +0x108). Until every triangle is used: a face with no free neighbour becomes a strip of its own; else the
// first face of the lowest nonempty bucket starts one. Its first edge is picked from how many free faces each
// edge touches; with tryAll the strip is tried from each of the three edges (0x2598A0 marks the face, 0x259A38
// grows the strip forward, and from the other side into the second list when that edge has free faces) and the
// edge giving the longest strip kept, then built for real. Each strip {indices +0, length +4, capacity +8,
// next +0xC} is pushed on `strips` (the backward part reversed in front, an odd one padded). Last the lists go
// back and 0x259570 frees the adjacency. Returns 1.
// 0x100-byte frame: the buckets +0..+0xC, the adjacency's outputs +0x10 / +0x20, the arguments +0x24..+0x30,
// the edges +0x3C / +0x40, the faces +0x38, the made count at the start +0x34, the best edge +0x44, the try
// +0x48, the best length +0x4C, t5 +0x50, ra +0x60, fp +0x70, s7..s0 +0x80..+0xF0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x259DC8, StripifyTriangles, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    Frame f(ctx, 0x100);
    const uint32_t sp = f.at(0);
    g.st32(sp + 0x24u, reg(ctx, 4));
    g.st32(sp + 0x28u, reg(ctx, 5));
    g.st32(sp + 0x30u, reg(ctx, 7));
    g.st32(sp + 0x2Cu, reg(ctx, 6));
    uint64_t s[16], fpSave[2]; // s0-s7, fp
    std::memcpy(s, &ctx->r[16], sizeof s);
    std::memcpy(fpSave, &ctx->r[30], sizeof fpSave);
    for (int i = 0; i < 8; ++i)
    {
        const uint32_t at = i == 7 ? 0x80u : 0xF0u - 0x10u * i; // s0..s6 at 0xF0..0x90, s7 at 0x80
        g.st64(f.at(at), s[2 * i]);
        g.st64(f.at(at + 8u), s[2 * i + 1]);
    }
    g.st64(f.at(0x70u), fpSave[0]);
    g.st64(f.at(0x78u), fpSave[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(f.at(0x60u), ra);
    const auto fn = [&](uint32_t target) { call(rdram, ctx, runtime, target); return reg64(ctx, 2); };
    const uint32_t engine = 0x730FC8u;
    const auto pool = [&]() { return g.ld32(engine + g.ld32(0x6B41A8u) + 4u); }; // the free list for the nodes
    const auto alloc = [&](uint32_t size, uint32_t flags) {
        setReg(ctx, 4, size);
        setReg(ctx, 5, flags);
        return static_cast<uint32_t>(fn(g.ld32(engine + 0x108u)));
    };
    const auto poolAlloc = [&](uint32_t flags) {
        setReg(ctx, 4, pool());
        setReg(ctx, 5, flags);
        return static_cast<uint32_t>(fn(g.ld32(engine + 0x118u)));
    };
    const auto poolFree = [&](uint32_t node) {
        setReg(ctx, 5, node);
        setReg(ctx, 4, pool());
        fn(g.ld32(engine + 0x11Cu));
    };
    const auto memcpyCall = [&](uint32_t to, uint32_t from, uint32_t bytes) {
        setReg(ctx, 4, to);
        setReg(ctx, 5, from);
        setReg(ctx, 6, bytes);
        fn(0x1D7F70u);
    };
    const uint32_t tris = g.ld32(sp + 0x24u), count = g.ld32(sp + 0x28u);
    const auto bucket = [&](uint32_t k) { return sp + k * 4u; };
    // the adjacency, and the faces in their buckets
    g.st32(sp + 0x20u, 0);
    for (uint32_t k = 0; k < 6; ++k)
        g.st32(sp + k * 4u, 0);
    g.st32(sp + 0x3Cu, 0);
    setReg(ctx, 4, count);
    setReg(ctx, 5, sp + 0x10u);
    setReg(ctx, 6, sp + 0x20u);
    setReg(ctx, 7, tris);
    g.st32(sp + 0x38u, static_cast<uint32_t>(fn(0x259660u)));
    g.st32(sp + 0x40u, 0);
    const uint32_t faces = g.ld32(sp + 0x38u);
    uint32_t i = 0;
    for (; i < g.ld32(sp + 0x28u) && g.ld32(sp + 0x28u) != 0; ++i)
    {
        const uint32_t face = g.ld32(faces + i * 4u);
        g.st32(face + 0x10u, g.ld32(bucket(g.ld8(face + 0x20u))));
        const uint32_t next = g.ld32(g.ld32(faces + i * 4u) + 0x10u);
        if (next != 0)
            g.st32(next + 0x14u, g.ld32(faces + i * 4u));
        g.st32(bucket(g.ld8(g.ld32(faces + i * 4u) + 0x20u)), g.ld32(faces + i * 4u));
        g.st32(g.ld32(faces + i * 4u) + 0x14u, 0);
    }
    if (i != 0)
        setReg(ctx, 6, faces + i * 4u);
    setReg(ctx, 7, i);
    // the two lists: forward (s4) and backward (s3)
    const uint32_t capacity = count * 2u + 2u;
    const uint32_t fwd = poolAlloc(0x10502u);
    g.st32(fwd + 4u, 0);
    g.st32(fwd + 8u, capacity);
    g.st32(fwd, alloc(capacity << 2, 0x10502u));
    const uint32_t back = poolAlloc(0x10502u);
    g.st32(back + 8u, capacity);
    g.st32(back + 4u, 0);
    g.st32(back, alloc(capacity << 2, 0x10502u));
    const auto pushStrip = [&]() { // a new strip node on the list
        const uint32_t node = poolAlloc(0x30502u);
        const uint32_t head = g.ld32(sp + 0x2Cu);
        g.st32(node + 0xCu, g.ld32(head));
        g.st32(head, node);
        return node;
    };
    // how many of an edge's faces are still free (flag +0x18 used, +0x1C used while trying)
    const auto freeFaces = [&](uint32_t edge, uint32_t flag) {
        uint32_t n = 0;
        for (uint32_t side = 4u; side <= 8u; side += 4u)
        {
            const uint32_t face = g.ld32(edge + side);
            if (face != 0 && g.ld32(face + flag) == 0)
                ++n;
        }
        return n;
    };
    uint32_t made = 0; // s7
    uint32_t lastSingle = 0; // a strip buffer left in a1 by a lone triangle
    bool lastWasSingle = false;
    while (count != 0)
    {
        g.st32(sp + 0x4Cu, 0);
        g.st32(sp + 0x48u, g.ld32(sp + 0x30u) != 0 ? 0u : 3u);
        const uint32_t lone = g.ld32(bucket(0));
        if (lone != 0) // a triangle with no free neighbour: a strip of its own
        {
            const uint32_t index = g.ld32(lone);
            const uint32_t node = pushStrip();
            g.st32(node + 8u, 3);
            g.st32(node + 4u, 3);
            const uint32_t buf = alloc(0xC, 0x30502u);
            g.st32(node, buf);
            const uint32_t tri = tris + index * 0x14u;
            g.st16(buf, g.ld16(tri));
            g.st16(g.ld32(node) + 2u, g.ld16(tri + 2u));
            g.st16(g.ld32(node) + 4u, g.ld16(tri + 4u));
            g.st32(g.ld32(bucket(0)) + 0x18u, 1);
            g.st32(g.ld32(bucket(0)) + 0x1Cu, 1);
            const uint32_t next = g.ld32(g.ld32(bucket(0)) + 0x10u);
            g.st32(bucket(0), next);
            if (next != 0)
                g.st32(next + 0x14u, 0);
            lastSingle = g.ld32(node);
            lastWasSingle = true;
            ++made;
        }
        else
        {
            lastWasSingle = false;
            uint32_t b = 1;
            while (g.ld32(bucket(b)) == 0)
                ++b;
            const uint32_t t5 = b << 2;
            const uint32_t face = g.ld32(sp + t5);
            const uint32_t e1 = g.ld32(face + 4u), e2 = g.ld32(face + 8u), e3 = g.ld32(face + 0xCu);
            // the first edge
            uint32_t start;
            if (freeFaces(e3, 0x18u) >= 2 && freeFaces(e2, 0x18u) >= 2)
                start = 1;
            else if (freeFaces(e1, 0x18u) >= 2 && freeFaces(e3, 0x18u) >= 2)
                start = 2;
            else if (freeFaces(e2, 0x18u) >= 2 && freeFaces(e1, 0x18u) >= 2)
                start = 0;
            else if (freeFaces(e2, 0x18u) < freeFaces(e1, 0x18u))
                start = freeFaces(e3, 0x18u) < freeFaces(e1, 0x18u) ? 2u : 1u;
            else
                start = (freeFaces(e3, 0x18u) < freeFaces(e2, 0x18u)) ? 0u : 1u;
            const uint32_t first = start; // s6
            g.st32(sp + 0x34u, made);
            g.st32(sp + 0x44u, first);
            bool trying;
            do
            {
                const uint32_t attempt = g.ld32(sp + 0x48u);
                const uint32_t nextAttempt = attempt + 1u; // s1
                const uint32_t restart = g.ld32(sp + 0x34u) + 1u;
                for (uint32_t k = 0; k < g.ld32(sp + 0x28u) && g.ld32(sp + 0x28u) != 0; ++k)
                {
                    const uint32_t fk = g.ld32(faces + k * 4u);
                    g.st32(fk + 0x1Cu, g.ld32(fk + 0x18u));
                }
                g.st32(sp + 0x48u, nextAttempt);
                uint32_t edge; // s0
                if (attempt == 1u)
                    edge = (first + 1u) % 3u;
                else if (static_cast<int32_t>(attempt) < 2)
                    edge = attempt == 0 ? first % 3u : g.ld32(sp + 0x44u);
                else if (attempt == 2u)
                    edge = (first + 2u) % 3u;
                else
                    edge = g.ld32(sp + 0x44u);
                const uint32_t fc = g.ld32(sp + t5);
                if (edge == 1u)
                {
                    g.st32(sp + 0x40u, g.ld32(fc + 8u));
                    g.st32(sp + 0x3Cu, g.ld32(fc + 0xCu));
                }
                else if (edge == 0u)
                {
                    g.st32(sp + 0x40u, g.ld32(fc + 4u));
                    g.st32(sp + 0x3Cu, g.ld32(fc + 8u));
                }
                else if (edge == 2u)
                {
                    g.st32(sp + 0x40u, g.ld32(fc + 0xCu));
                    g.st32(sp + 0x3Cu, g.ld32(fc + 4u));
                }
                made = restart;
                trying = static_cast<int32_t>(nextAttempt) < 4;
                // the strip starts with the face's triangle turned to that edge
                const uint32_t tri = tris + g.ld32(g.ld32(sp + t5)) * 0x14u;
                const uint32_t i0 = tri + (edge % 3u) * 2u, i1 = tri + ((edge + 1u) % 3u) * 2u, i2 = tri + ((edge + 2u) % 3u) * 2u;
                const uint32_t buf = g.ld32(fwd);
                g.st16(buf, g.ld16(i0));
                g.st16(g.ld32(fwd) + 2u, g.ld16(i1));
                g.st16(g.ld32(fwd) + 4u, g.ld16(i2));
                g.st32(fwd + 4u, 3);
                const uint64_t t5Full[2] = {sx(t5), [&] { uint64_t w[2]; std::memcpy(w, &ctx->r[13], 16); return w[1]; }()};
                setReg(ctx, 4, g.ld32(sp + t5));
                setReg(ctx, 5, sp);
                setReg(ctx, 6, nextAttempt);
                setReg(ctx, 7, i1);
                setReg(ctx, 8, ((edge + 2u) % 3u) * 2u);
                setReg(ctx, 9, edge + 2u);
                setReg(ctx, 10, 0x14);
                setReg(ctx, 11, buf);
                setReg64(ctx, 13, t5Full[0]);
                g.st64(sp + 0x50u, t5Full[0]);
                g.st64(sp + 0x58u, t5Full[1]);
                fn(0x2598A0u); // the face is used
                setReg(ctx, 4, fwd);
                setReg(ctx, 5, g.ld32(sp + 0x3Cu));
                setReg(ctx, 6, sp);
                setReg(ctx, 7, tris);
                setReg(ctx, 8, nextAttempt);
                made += static_cast<uint32_t>(fn(0x259A38u)); // forward
                std::memcpy(&ctx->r[13], t5Full, 16);
                const uint32_t other = g.ld32(sp + 0x40u);
                const bool backward = freeFaces(other, trying ? 0x1Cu : 0x18u) != 0;
                setReg(ctx, 8, nextAttempt);
                if (backward)
                {
                    // the other way: the first two indices swapped, grown into the second list
                    const uint32_t bbuf = g.ld32(back);
                    g.st16(bbuf, g.ld16(g.ld32(fwd) + 2u));
                    g.st16(g.ld32(back) + 2u, g.ld16(g.ld32(fwd)));
                    g.st32(back + 4u, 2);
                    setReg(ctx, 4, back);
                    setReg(ctx, 5, g.ld32(sp + 0x40u));
                    setReg(ctx, 6, sp);
                    setReg(ctx, 7, tris);
                    setReg(ctx, 9, g.ld32(back));
                    setReg(ctx, 10, g.ld32(back));
                    g.st64(sp + 0x50u, t5Full[0]);
                    g.st64(sp + 0x58u, t5Full[1]);
                    made += static_cast<uint32_t>(fn(0x259A38u));
                    std::memcpy(&ctx->r[13], t5Full, 16);
                    const uint32_t len = g.ld32(back + 4u);
                    if (len & 1u) // keep the winding: pad an odd backward part
                    {
                        const uint32_t at = g.ld32(back) + len * 2u;
                        g.st16(at, g.ld16(at - 4u));
                        g.st32(back + 4u, g.ld32(back + 4u) + 1u);
                    }
                }
                if (g.ld32(sp + 0x4Cu) < made)
                {
                    g.st32(sp + 0x44u, edge);
                    g.st32(sp + 0x4Cu, made);
                }
                if (trying)
                    continue;
                // built for real: the strip node
                const uint32_t node = pushStrip();
                if (backward)
                {
                    g.st32(node + 4u, 0);
                    const uint32_t total = g.ld32(fwd + 4u) + g.ld32(back + 4u) - 2u;
                    g.st32(node + 8u, total);
                    g.st32(node, alloc(total << 2, 0x30502u));
                    // the backward part reversed (down to its third index), then the forward part
                    while (g.ld32(back + 4u) >= 3u)
                    {
                        const uint32_t len = g.ld32(back + 4u);
                        g.st16(g.ld32(node) + g.ld32(node + 4u) * 2u, g.ld16(g.ld32(back) + len * 2u - 2u));
                        g.st32(node + 4u, g.ld32(node + 4u) + 1u);
                        g.st32(back + 4u, len - 1u);
                    }
                    memcpyCall(g.ld32(node) + g.ld32(node + 4u) * 2u, g.ld32(fwd), g.ld32(fwd + 4u) << 2);
                    g.st32(node + 4u, g.ld32(node + 8u));
                }
                else
                {
                    g.st32(node + 8u, g.ld32(fwd + 4u));
                    g.st32(node + 4u, g.ld32(fwd + 4u));
                    g.st32(node, alloc(g.ld32(fwd + 4u) << 2, 0x30502u));
                    memcpyCall(g.ld32(node), g.ld32(fwd), g.ld32(fwd + 4u) << 2);
                }
            } while (trying);
        }
        if (!(made < g.ld32(sp + 0x28u)))
            break;
    }
    // the lists go back, then the adjacency
    if (lastWasSingle)
        setReg(ctx, 5, lastSingle);
    setReg(ctx, 4, g.ld32(back));
    fn(g.ld32(engine + 0x10Cu));
    g.st32(back, 0);
    poolFree(back);
    setReg(ctx, 4, g.ld32(fwd));
    fn(g.ld32(engine + 0x10Cu));
    g.st32(fwd, 0);
    poolFree(fwd);
    setReg(ctx, 4, g.ld32(sp + 0x28u));
    setReg(ctx, 5, sp + 0x10u);
    setReg(ctx, 6, g.ld32(sp + 0x20u));
    setReg(ctx, 7, g.ld32(sp + 0x38u));
    fn(0x259570u);
    std::memcpy(&ctx->r[16], s, sizeof s);
    std::memcpy(&ctx->r[30], fpSave, sizeof fpSave);
    setReg64(ctx, 31, ra);
    setReg64(ctx, 2, 1);
    retVoid(ctx);
}
