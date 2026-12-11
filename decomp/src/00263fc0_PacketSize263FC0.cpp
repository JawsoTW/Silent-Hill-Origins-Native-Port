// 0x263FC0 PacketSize263FC0(instance, vertices, entries, *batch, *perChain, *batches) (the PS2 pipeline's per-mesh
// packet size): with the object's layout block (instance +4; block +0xB8 when instance +0xC's first word has bit 0 or 3,
// else +0x1F0; its second batch size +0x10 / +0x14 when instance +0x24 is set, else +8 / +0xC) the vertices are split
// into batches of the block's batch size overlapping by its skip (batches = (vertices - skip - 1 + batch - skip) /
// (batch - skip), with the game's break 7 for a 0 divisor), the block's (instance +0x24 + 10) attribute entries are
// copied to entries (0x18 bytes each), and the packet's quadword count is added up. With the object's +0xB4 (all
// attributes batched): each attribute slot with a header (entries +0x10 / +0x28 / +0x40 / +0x58 / +0x70 / +0x88)
// adds its data (12 / 8 / 6 / 4 / 2 / 1.5 bytes per vertex) and the running header sizes go to +0x14 ... +0x8C (and
// +0x104 / +0x11C for the second set), plus 9 quadwords per chain of perChain batches. Without it: unbatched
// attributes add vertices * their size (descriptor +4) in words and get their data address in entry +8 (or +0xC), the
// batched ones their header offsets. Writes batch, perChain and batches; returns quadwords * 16 + 0x22F.
// PS2RECOMP-QUIRK: a division by 0 gives lo = 0xFFFFFFFF as PS2Recomp's divu does and goes on after handleBreak; on
// the PS2 the break 7 traps.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x263FC0, PacketSize263FC0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    static const uint32_t kAt[6] = {0x50, 0x40, 0x30, 0x20, 0x10, 0x00}; // s0-s5
    for (int i = 0; i < 6; ++i)
        std::memcpy(&rdram[frame.at(kAt[i])], &ctx->r[16 + i], 16);
    auto divu = [](uint32_t a, uint32_t b) { return b != 0 ? a / b : 0xFFFFFFFFu; };
    auto brk = [&]() { runtime->handleBreak(rdram, ctx); }; // break 0, 7
    auto mul = [](uint32_t a, uint32_t b) { return static_cast<uint32_t>(static_cast<int32_t>(a) * static_cast<int64_t>(static_cast<int32_t>(b))); };
    auto sra = [](uint32_t v, int n) { return static_cast<uint32_t>(static_cast<int32_t>(v) >> n); };
    auto hword = [&](uint32_t a) { return static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(a)))); };

    const uint32_t inst = reg(ctx, 4), vertices = reg(ctx, 5), out = reg(ctx, 6);
    const uint32_t batchOut = reg(ctx, 7), perChainOut = reg(ctx, 8), batchesOut = reg(ctx, 9);
    const uint32_t o = g.ld32(inst + 4u);
    const uint32_t blk = (g.ld32(g.ld32(inst + 0xCu)) & 9u) != 0 ? o + 0xB8u : o + 0x1F0u;
    const bool second = g.ld32(inst + 0x24u) != 0;
    const uint32_t batch = g.ld32(blk + (second ? 0x10u : 8u));
    const uint32_t perChain = g.ld32(blk + (second ? 0x14u : 0xCu));
    const uint32_t skip = g.ld8(blk + 1u);
    const uint32_t step = batch - skip;
    if (step == 0)
        brk();
    const uint32_t batches = divu(vertices - skip - 1u + step, step);
    const uint32_t t7 = batches - 1u;
    const uint32_t total = mul(skip, t7) + vertices; // vertices with the overlaps
    if (g.ld32(inst + 0x24u) + 10u != 0)
        for (uint32_t k = 0; k < g.ld32(inst + 0x24u) + 10u; ++k) // the attribute entries
        {
            uint8_t e[0x18];
            for (uint32_t b = 0; b < 0x18; ++b)
                e[b] = g.ld8(blk + 0x18u + 0x18u * k + b);
            for (uint32_t b = 0; b < 0x18; ++b)
                g.st8(out + 0x18u * k + b, e[b]);
        }

    uint32_t qw = 0;
    const uint32_t lastBatch = total - mul(batch, t7); // vertices in the last batch
    if (g.ld8(o + 0xB4u) != 0)
    {
        const uint32_t spare = mul(batch, batches) - total;
        uint32_t headers = 1, size = 0;
        const uint32_t h10 = hword(out + 0x10u);
        if (h10 != 0)
        {
            headers = 2;
            qw = (total * 3u + 3u) >> 2;
        }
        g.st16(out + 0x14u, 0);
        if (h10 != 0)
            size = sra(spare * 3u, 2);
        const uint32_t h28 = hword(out + 0x28u);
        g.st16(out + 0x2Cu, static_cast<uint16_t>(size));
        if (h28 != 0)
        {
            ++headers;
            qw += total;
        }
        const uint32_t h40 = hword(out + 0x40u);
        if (h28 != 0)
            size += spare;
        if (h40 != 0)
        {
            ++headers;
            qw += (total * 2u + 3u) >> 2;
        }
        g.st16(out + 0x44u, static_cast<uint16_t>(size));
        if (h40 != 0)
            size += sra(spare, 1);
        const uint32_t h58 = hword(out + 0x58u);
        g.st16(out + 0x5Cu, static_cast<uint16_t>(size));
        if (h58 != 0)
        {
            ++headers;
            qw += total;
        }
        const uint32_t h70 = hword(out + 0x70u);
        if (h58 != 0)
            size += spare;
        if (h70 != 0)
        {
            ++headers;
            qw += (total + 3u) >> 2;
        }
        g.st16(out + 0x74u, static_cast<uint16_t>(size));
        if (h70 != 0)
            size += sra(spare, 2);
        const uint32_t h88 = hword(out + 0x88u);
        if (h88 != 0)
        {
            ++headers;
            qw += mul((batch * 3u + 15u) >> 4, t7) + ((lastBatch * 3u + 15u) >> 4);
        }
        g.st16(out + 0x8Cu, static_cast<uint16_t>(size));
        if (g.ld32(inst + 0x24u) != 0) // the second set: positions again and one more 1.5-byte attribute
        {
            if (h88 != 0)
                size += ((batch * 3u + 15u) >> 4) - ((lastBatch * 3u + 15u) >> 4);
            g.st16(out + 0x104u, static_cast<uint16_t>(size));
            size += sra(spare * 3u, 2);
            qw += (total * 3u + 3u) >> 2;
            g.st16(out + 0x11Cu, static_cast<uint16_t>(size));
            qw += mul((batch * 3u + 15u) >> 4, t7) + ((lastBatch * 3u + 15u) >> 4);
            headers += 2u; // the two second-set headers
        }
        if (perChain == 0)
            brk();
        const uint32_t chains = divu(batches + perChain - 1u, perChain);
        qw += mul(headers, batches) + chains * 9u;
    }
    else
    {
        const uint32_t desc = o + 0x20u;
        uint32_t data = mul(g.ld8(o + 0xB5u) + 1u, batches * 2u);
        uint32_t size = 0;
        for (uint32_t i = 0; i < 10; ++i)
        {
            const uint32_t f = g.ld32(desc + 8u * i);
            if ((f & 1u) == 0)
                continue;
            const uint32_t e = out + 0x18u * i;
            if ((f & 0x2000u) == 0) // not batched: all its data in one block
            {
                const uint32_t words = (vertices * g.ld32(o + 0x24u + 8u * i) + 3u) >> 2;
                g.st16(e + 0x14u, 0);
                g.st32(e + 0u, vertices);
                g.st32(e + 4u, vertices);
                qw += words;
                continue;
            }
            if (i >= 6)
                continue;
            // a batched attribute: its data address from its header (the second set's when instance +0x24 is set)
            const bool two = g.ld32(inst + 0x24u) != 0;
            static const uint32_t kHeader[6] = {0x10, 0x28, 0x40, 0x58, 0x70, 0x88};
            static const uint32_t kBase[6] = {0x08, 0x20, 0x38, 0x50, 0x68, 0x80};
            const uint32_t h = hword(out + kHeader[i] + (two ? 2u : 0u));
            const uint32_t base = g.ld32(out + kBase[i] + (two ? 4u : 0u));
            uint32_t full, last;
            switch (i)
            {
            case 0: full = (batch * 3u + 3u) >> 2; last = sra(lastBatch * 3u + 3u, 2); break;
            case 2: full = (batch + 1u) >> 1; last = sra(lastBatch + 1u, 1); break;
            case 4: full = (batch + 3u) >> 2; last = sra(lastBatch + 3u, 2); break;
            case 5: full = (batch * 3u + 15u) >> 4; last = sra(lastBatch * 3u + 15u, 4); break;
            default: full = batch; last = lastBatch; break; // 1, 3: a quadword per vertex
            }
            g.st16(e + 0x14u, static_cast<uint16_t>(size));
            data = mul(h, t7) + base + full + 1u;
            size += full - last;
        }
        if (g.ld32(inst + 0x24u) != 0)
        {
            const uint32_t pos = (batch * 3u + 3u) >> 2;
            g.st16(out + 0x104u, static_cast<uint16_t>(size));
            size += pos - sra(lastBatch * 3u + 3u, 2);
            const uint32_t extra = (batch * 3u + 15u) >> 4;
            g.st16(out + 0x11Cu, static_cast<uint16_t>(size));
            data = g.ld32(out + 0x114u) + mul(hword(out + 0x11Au), t7) + extra + 1u;
            size += extra - sra(lastBatch * 3u + 15u, 4);
        }
        data -= size;
        qw += data;
        uint32_t n24 = g.ld32(inst + 0x24u);
        for (uint32_t j = 0; j < n24 + 10u; ++j) // the unbatched attributes' data addresses, one after another
        {
            const uint32_t f = g.ld32(desc + 8u * j);
            if ((f & 1u) == 0 || (f & 0x2000u) != 0)
                continue;
            g.st32(out + 0x18u * j + (n24 == 0 ? 8u : 0xCu), data);
            const uint32_t sz = g.ld32(o + 0x24u + 8u * j);
            n24 = g.ld32(inst + 0x24u);
            data += (vertices * sz + 3u) >> 2;
        }
    }
    g.st32(batchOut, batch);
    g.st32(perChainOut, perChain);
    g.st32(batchesOut, batches);
    for (int i = 0; i < 6; ++i)
        std::memcpy(&ctx->r[16 + i], &rdram[frame.at(kAt[i])], 16);
    ret(ctx, (qw << 4) + 0x22Fu);
}
