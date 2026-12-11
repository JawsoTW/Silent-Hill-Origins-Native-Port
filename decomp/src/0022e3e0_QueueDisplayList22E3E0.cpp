// 0x22E3E0 QueueDisplayList22E3E0(address, tag): adds a DMA chain entry (tag word, address) to the list the GS
// interrupt walks (0x6B3EE4 its end, 0x6B3EE0 its limit). Before that it sends what is queued (0x22DCE8, when
// there is a packet at 0x6B412C or 0x6B4160) and closes an open DMA chain the same way 0x22FD98 does.
//   - Room in the list: the entry goes at the end.
//   - Else a new list block starts at the next 64-byte boundary of gp - 0x7194 (the block area's free pointer; in
//     the game 0x6B3EDC), if 0x80 bytes still fit below 0x6B3ED8: the old end gets a 0x7F link word pointing to it
//     and the limit becomes the block + 0x78.
//   - Else the entry is written at the end anyway, the end moves (through gp - 0x718C, in the game 0x6B3EE4) and
//     the GS is let drain (0x22E120).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x22E3E0, QueueDisplayList22E3E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28);
    const uint32_t address = reg(ctx, 4), tag = reg(ctx, 5);
    setReg64(ctx, 16, reg64(ctx, 5)); // s0 / s1 as the game keeps them (callees save them)
    setReg64(ctx, 17, reg64(ctx, 4));
    if ((g.ld32(0x6B412Cu) | g.ld32(0x6B4160u)) != 0)
        call(rdram, ctx, runtime, 0x22DCE8u, {});

    const uint32_t chainAddr = 0x6B3EB0u, chainAddr2 = 0x6B3EB4u, chainFirst = 0x6B3EB8u, lastTag = 0x6B3EBCu;
    if (g.ld32(chainFirst) != 0) // close the open chain
    {
        if ((g.ld32(0x1000D000u) & 0x100u) != 0) // a running scratchpad-to-RAM DMA: CPCOND0 follows it
            g.st32(0x1000E020u, 0x100);
        // PS2RECOMP-QUIRK: the recompiler takes bc0f as never branching (CPCOND0 always true): no wait
        const uint32_t tagAt = g.ld32(gp - 0x71B4u); // the game's gp - 0x71B4 is 0x6B3EBC
        if (g.ld32(chainAddr2) != 0)
        {
            g.st32(tagAt, 0x1121);
            g.st32(g.ld32(lastTag) + 4u, g.ld32(chainAddr));
            const uint32_t last = g.ld32(lastTag);
            g.st32(lastTag, last + 8u);
            g.st32(last + 8u, 0x122);
            g.st32(g.ld32(lastTag) + 4u, g.ld32(chainAddr2));
        }
        else
        {
            g.st32(g.ld32(lastTag), g.ld32(chainFirst));
            g.st32(g.ld32(lastTag) + 4u, g.ld32(chainAddr));
        }
        g.st32(chainAddr, 0);
        g.st32(chainAddr2, 0);
        g.st32(chainFirst, 0);
        g.st32(lastTag, 0);
    }

    const uint32_t listEnd = 0x6B3EE4u, listLimit = 0x6B3EE0u;
    const uint32_t end = g.ld32(listEnd);
    const uint32_t freeAt = g.ld32(gp - 0x7194u);
    uint64_t v0;
    auto append = [&]() // the address half of the entry at the end, which moves on
    {
        g.st32(g.ld32(listEnd) + 4u, address);
        v0 = sext(g.ld32(listEnd) + 8u);
        g.st32(listEnd, static_cast<uint32_t>(v0));
    };
    if (end < g.ld32(listLimit))
    {
        g.st32(end, tag);
        append();
    }
    else
    {
        const uint32_t block = (freeAt + 0x3Fu) & ~0x3Fu;
        if (!(g.ld32(0x6B3ED8u) < block + 0x80u))
        {
            g.st32(gp - 0x7194u, block + 0x80u);
            g.st32(listLimit, block + 0x78u);
            g.st32(end, 0x7F); // link to the new block
            g.st32(g.ld32(listEnd) + 4u, block);
            g.st32(listEnd, block);
            g.st32(block, tag);
            append();
        }
        else
        {
            g.st32(end, tag);
            g.st32(g.ld32(listEnd) + 4u, address);
            g.st32(gp - 0x718Cu, g.ld32(listEnd) + 8u); // the game's gp - 0x718C is 0x6B3EE4
            setReg64(ctx, 4, 1);
            setReg64(ctx, 5, sext(block));
            setReg64(ctx, 6, sext(end));
            call(rdram, ctx, runtime, 0x22E120u, {});
            v0 = reg64(ctx, 2);
        }
    }
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x20)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, v0);
    ctx->pc = reg(ctx, 31);
}
