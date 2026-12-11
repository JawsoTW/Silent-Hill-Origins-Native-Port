// 0x2DA2E0 InitPacketHeader (hdr, owner, flags, offset): hdr->+0 = owner, +0x1C = flags, +0x20 = data = hdr + offset.
// With flags bit 0 it builds two lists in a block: the block is data (+ owner->+0x40 low 28 bits, + 4 more with bit 1)
// or, when data is 0, hdr + 0x28 (bit 1: + 0x2C). Block: +0 = first table (12-byte self-linked nodes, owner->+0x4C->+0xC
// of them), +4 = second table after it (8-byte self-linked nodes, count owner->+0x4C->+0xE). Then with flags bit 1 it
// clears the word at data + owner->+0x40 (or hdr + 0x28 if data is 0), and makes +0xC an empty ring with +0x14 = +0x18 = 0.
// Returns hdr + 0xC
#include "decomp_d.h"

PS2X_DECOMP(0x2DA2E0, InitPacketHeader, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t hdr = arg(ctx, 0), owner = arg(ctx, 1), flags = arg(ctx, 2);
    const uint32_t data = hdr + arg(ctx, 3);
    const uint32_t kOffsetMask = 0x0FFFFFFF;
    g.st32(hdr + 0x00, owner);
    g.st32(hdr + 0x1C, flags);
    g.st32(hdr + 0x20, data);
    if (flags & 1)
    {
        uint32_t block;
        if (data != 0)
            block = data + (g.ld32(owner + 0x40) & kOffsetMask) + ((flags & 2) ? 4u : 0u);
        else
            block = (flags & 2) ? hdr + 0x2C : hdr + 0x28;
        const uint32_t nodes = block + 8;
        g.st32(block + 0, nodes);
        g.st32(block + 4, nodes + g.ld16(g.ld32(owner + 0x4C) + 0xC) * 12);
        const uint32_t count12 = g.ld16(g.ld32(owner + 0x4C) + 0xC);
        for (uint32_t i = 0; i < count12; i = (i + 1) & 0xFFFF)
        {
            const uint32_t node = nodes + i * 12;
            g.st32(node + 8, node);
            g.st32(node + 0, node);
            g.st32(node + 4, node);
        }
        const uint32_t count8 = g.ld16(g.ld32(owner + 0x4C) + 0xE);
        const uint32_t second = g.ld32(block + 4);
        for (uint32_t i = 0; i < count8; i = (i + 1) & 0xFFFF)
        {
            const uint32_t node = second + i * 8;
            g.st32(node + 4, node);
            g.st32(node + 0, node);
        }
    }
    if (g.ld32(hdr + 0x1C) & 2)
    {
        const uint32_t dataNow = g.ld32(hdr + 0x20);
        const uint32_t word = dataNow != 0 ? dataNow + (g.ld32(g.ld32(hdr) + 0x40) & kOffsetMask) : hdr + 0x28;
        g.st32(word, 0);
    }
    const uint32_t ring = hdr + 0xC;
    g.st32(hdr + 0x14, 0);
    g.st32(hdr + 0x10, ring);
    g.st32(hdr + 0x0C, ring);
    g.st32(hdr + 0x18, 0);
    ret(ctx, ring);
}
