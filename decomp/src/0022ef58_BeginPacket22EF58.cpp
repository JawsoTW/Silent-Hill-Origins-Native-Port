// 0x22EF58 BeginPacket(mode, quadwords): makes room for a packet of quadwords (+ 4) and opens it. The driver's
// state word (0x6B3EF4): 0x1101 while packets go into a scratchpad half (sent to the RAM buffer 0x6B3EAC by DMA),
// bit 31 while an open DMA cnt tag in the RAM buffer (0x6B3EF0) collects them; mode bit 31 asks for that tag (one
// more quadword). Returns 1, or 0 when even an empty buffer could not hold the packet.
//   - Scratchpad chain open and the RAM buffer (0x6B3ED8 its end) has room: if it does not fit in the half (8 KB),
//     the half is sent first (as 0x22F4F8). The block area start (0x6B3EDC) moves past where the packet will land.
//     Then the cnt tag follows the mode: an open one that is not wanted is closed (DMA cnt + VIF DIRECT of the
//     quadwords since it, uncached; an empty one is dropped), and a wanted one is opened after sending the half.
//   - Else the queue is sent (0x22DCE8; the extra quadword is dropped again unless a tag is wanted and none is
//     open), the DMA list gets a new block if it is full (as 0x22E3E0), and a new scratchpad chain starts at the
//     block area rounded up to 128 bytes if the packet fits below the buffer end (with a cnt tag there for mode).
//   - If it does not fit, the GS is let drain (0x22E120) and it starts over (with quadwords 4 more each time, as
//     the game does), unless the packet would not fit in 0x6B3EC8 - 0xC0 bytes at all: then 0.
// Several of the words are read or written through gp as well (gp - 0x717C 0x6B3EF4, gp - 0x7180 0x6B3EF0,
// gp - 0x71C4 0x6B3EAC, gp - 0x6F44 0x6B412C, gp - 0x7194 0x6B3EDC, gp - 0x718C 0x6B3EE4 in the game).
#include "ps2x_decomp.h"
#include "ps2x_pkt_12408.h" // port 12408
#include <cstring>

PS2X_DECOMP(0x22EF58, BeginPacket, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28);
    const uint32_t kChcr = 0x1000D000u, kMadr = 0x1000D010u, kQwc = 0x1000D020u, kSadr = 0x1000D080u;
    const uint32_t kPcr = 0x1000E020u, kStat = 0x1000E010u;
    const uint32_t half = 0x6B3EA8u, ramBuffer = 0x6B3EACu, write = 0x6B412Cu, pending = 0x6B4164u;
    const uint32_t state = 0x6B3EF4u, cntTag = 0x6B3EF0u, bufferEnd = 0x6B3ED8u, blockArea = 0x6B3EDCu;
    const uint32_t listEnd = 0x6B3EE4u, listLimit = 0x6B3EE0u;
    const uint64_t kBit31 = 0xFFFFFFFF80000000ull; // lui 0x8000: and-ing with it keeps a word's top bits
    // PS2RECOMP-QUIRK: the recompiler takes bc0f as never branching (CPCOND0 always true): no wait for the DMA
    auto waitScratchDma = [&]()
    {
        if ((g.ld32(kChcr) & 0x100u) != 0)
            g.st32(kPcr, 0x100);
    };
    auto sendHalf = [&](uint32_t bytes) // the half's bytes to the RAM buffer (as 0x22F4F8)
    {
        waitScratchDma();
        g.st32(kStat, 0x100);
        const uint32_t from = g.ld32(half), to = g.ld32(ramBuffer);
        if (ps2x_pkt_12408::halvesInRam()) // port 12408: the halves are in main RAM: copied, no scratchpad DMA
            ps2x_pkt_12408::copyHalf(g, from, to, bytes);
        else
        {
            g.st32(kSadr, from);
            g.st32(kMadr, to);
            g.st32(kQwc, bytes >> 4);
            g.st32(kChcr, 0x100);
        }
        const uint32_t p = g.ld32(pending);
        uint32_t ramBufferNow;
        if (p != 0 && !ps2x_pkt_12408::insideHalves(p))
            ramBufferNow = g.ld32(gp - 0x71C4u);
        else
        {
            if (p != 0)
                g.st32(pending, (to + (p - from)) | 0x20000000u);
            ramBufferNow = g.ld32(ramBuffer);
        }
        g.st32(ramBuffer, ramBufferNow + bytes);
        const uint32_t other = g.ld32(half) ^ 0x2000u;
        g.st32(write, other);
        g.st32(half, other);
    };
    auto finish = [&](uint32_t v0)
    {
        std::memcpy(&ctx->r[16], &rdram[frame.at(0x20)], 16);
        std::memcpy(&ctx->r[17], &rdram[frame.at(0x10)], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };

    const uint64_t mode = reg64(ctx, 4);
    const uint64_t wantTag = mode & kBit31;
    uint32_t quadwords = reg(ctx, 5);
    setReg64(ctx, 16, reg64(ctx, 5)); // s0 / s1 as the game keeps them (callees save them)
    setReg64(ctx, 17, reg64(ctx, 4));
    uint64_t now = sext(g.ld32(state));
    for (;;)
    {
        quadwords += 4;
        if ((wantTag & ~now) != 0) // a tag wanted and none open: one quadword for it
            quadwords += 1;
        setReg64(ctx, 16, sext(quadwords));
        setReg64(ctx, 7, now); // a3 (the fakes see it)
        if (now != 0)
        {
            const uint32_t at = g.ld32(gp - 0x6F44u);
            bool reopen = (static_cast<uint32_t>(now) & 0x7FFFFFFFu) != 0x1101u;
            if (!reopen)
            {
                const uint32_t bytes = quadwords << 4, used = at - g.ld32(half);
                if (!(g.ld32(ramBuffer) + used + bytes < g.ld32(bufferEnd)))
                {
                    reopen = true;
                    setReg64(ctx, 5, sext(bytes));
                }
                else
                {
                    uint32_t ramNow;
                    if (used + bytes < 0x2001u || at == 0 || used == 0) // fits in the half (or it is empty)
                        ramNow = g.ld32(gp - 0x71C4u);
                    else
                    {
                        sendHalf(used);
                        ramNow = g.ld32(ramBuffer);
                    }
                    const uint32_t w = g.ld32(write), h = g.ld32(half);
                    g.st32(blockArea, ramNow + bytes + w - h);
                    const uint64_t open = sext(g.ld32(state)) & kBit31;
                    if (open == mode)
                        return finish(1);
                    const uint32_t tagAt = g.ld32(gp - 0x7180u);
                    if ((sext(g.ld32(state)) & ~mode & kBit31) != 0) // close the open tag
                    {
                        const uint32_t qwc = ((ramNow - tagAt + (w - h)) >> 4) - 1u;
                        if (qwc == 0)
                            g.st32(ramBuffer, ramNow - 0x10u); // nothing in it: drop it
                        else
                        {
                            const uint32_t t = tagAt | 0x20000000u;
                            g.st64(t & ~0xFu, 0x10000000ull | qwc);                         // DMA cnt
                            g.st64((t & ~0xFu) + 8u, static_cast<uint64_t>(0x50000000u | qwc) << 32); // VIF DIRECT
                        }
                        g.st32(cntTag, 0);
                        g.st32(state, g.ld32(state) & 0x7FFFFFFFu);
                    }
                    if ((~sext(g.ld32(state)) & mode & kBit31) != 0) // open a tag
                    {
                        const uint32_t at2 = g.ld32(gp - 0x6F44u);
                        const uint32_t used2 = at2 != 0 ? at2 - g.ld32(half) : 0;
                        if (used2 != 0)
                            sendHalf(used2);
                        const uint32_t tag = g.ld32(ramBuffer);
                        const uint32_t s = g.ld32(state);
                        g.st32(cntTag, tag);
                        g.st32(ramBuffer, tag + 0x10u);
                        g.st32(gp - 0x717Cu, s | 0x80000000u);
                    }
                    return finish(1);
                }
            }
            // send what is queued and start a new chain
            if ((wantTag & ~now) != 0)
                quadwords -= 1;
            setReg64(ctx, 4, ~now);
            setReg64(ctx, 6, sext(at));
            setReg64(ctx, 7, now);
            setReg64(ctx, 16, sext(quadwords));
            call(rdram, ctx, runtime, 0x22DCE8u, {});
        }
        // a new block for the DMA list if it is full (as 0x22E3E0)
        const uint32_t end = g.ld32(listEnd);
        uint32_t area;
        setReg64(ctx, 6, sext(end));
        if (end < g.ld32(listLimit) - 8u)
            area = g.ld32(gp - 0x7194u);
        else
        {
            const uint32_t block = (g.ld32(blockArea) + 0x3Fu) & ~0x3Fu;
            if (block + 0x80u < g.ld32(bufferEnd))
            {
                g.st32(blockArea, block + 0x80u);
                g.st32(listLimit, block + 0x78u);
                g.st32(end, 0x7F); // link to the new block
                g.st32(g.ld32(listEnd) + 4u, block);
                g.st32(gp - 0x718Cu, block);
                area = g.ld32(blockArea);
            }
            else
                area = 0;
        }
        if (mode != 0)
            quadwords += 1;
        if (area != 0)
        {
            const uint32_t start = (area + 0x7Fu) & ~0x7Fu, after = start + (quadwords << 4);
            if (!(g.ld32(bufferEnd) < after)) // a new scratchpad chain
            {
                g.st32(blockArea, after);
                g.st32(write, g.ld32(half));
                g.st32(state, 0x1101);
                g.st32(0x6B3EE8u, start);
                g.st32(gp - 0x71C4u, start);
                if (mode != 0) // with its cnt tag
                {
                    g.st32(ramBuffer, start + 0x10u);
                    g.st32(state, 0x80001101u);
                    g.st32(cntTag, start);
                }
                return finish(1);
            }
            setReg64(ctx, 5, sext(after));
        }
        else
            setReg64(ctx, 5, 0);
        const uint32_t undo = quadwords - 1u;
        setReg64(ctx, 4, sext(undo));
        if (mode != 0)
            quadwords = undo;
        setReg64(ctx, 16, sext(quadwords));
        if (g.ld32(0x6B3EC8u) < (quadwords << 4) + 0xC0u)
            return finish(0);
        call(rdram, ctx, runtime, 0x22E120u, {});
        now = sext(g.ld32(gp - 0x717Cu));
    }
}
