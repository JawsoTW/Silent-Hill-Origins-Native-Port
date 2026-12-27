// 0x22E958 BeginVu1Packet(quadwords): 0x22EF58 for the VU1 path (state word 0x6B3EF4 = 0x102: packets go
// into a scratchpad half that the DMA sends to the RAM buffer 0x6B3EAC). Makes room for quadwords + 1. Returns 1,
// or 0 when even an empty buffer could not hold it.
//   - Already 0x102 with room in the RAM buffer: the half is sent first if the packet does not fit in it (8 KB),
//     and the block area start (gp - 0x7194, the game's 0x6B3EDC) moves past where the packet will land.
//   - Else, with an open GIF-direct part (0x6B4160) and room after it, that chain is ended where it is: an open cnt
//     tag (state bit 31) is closed (or dropped when empty), four quadwords go at the write pointer (DMA end tag of
//     3 with VIF FLUSH / DIRECT 2, a GIF tag with one A+D writing 0 to register 0x7F, VIF FLUSHA and MSKPATH3), the
//     half is sent, the part's tag becomes a DMA next to the RAM buffer rounded up to 128 bytes (- 0x10), and the
//     packet goes there in state 0x102.
//   - Else the queue is sent (0x22DCE8, unless the state was 0), the DMA list gets a new block when its end
//     reached its limit (as 0x22E3E0), and a new 0x102 chain starts at the block area + 0x8F rounded down to 128
//     bytes, - 0x10, if the packet fits below the buffer end (0x6B3ED8).
//   - If it does not fit, the GS is let drain (0x22E120) and it starts over, unless the packet would not fit in
//     0x6B3EC8 - 0x130 bytes at all: then 0.
// Several of the words are read or written through gp as well (gp - 0x717C 0x6B3EF4, gp - 0x6F10 0x6B4160,
// gp - 0x71C8 0x6B3EA8, gp - 0x71C4 0x6B3EAC, gp - 0x6F44 0x6B412C, gp - 0x7194 0x6B3EDC, gp - 0x718C 0x6B3EE4 in
// the game).
#include "ps2x_decomp.h"
#include "ps2x_pkt_12408.h" // port 12408
#include <cstring>

PS2X_DECOMP(0x22E958, BeginVu1Packet, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28);
    const uint32_t kChcr = 0x1000D000u, kMadr = 0x1000D010u, kQwc = 0x1000D020u, kSadr = 0x1000D080u;
    const uint32_t kPcr = 0x1000E020u, kStat = 0x1000E010u;
    const uint32_t half = 0x6B3EA8u, ramBuffer = 0x6B3EACu, write = 0x6B412Cu, pending = 0x6B4164u;
    const uint32_t state = 0x6B3EF4u, cntTag = 0x6B3EF0u, bufferEnd = 0x6B3ED8u, blockArea = 0x6B3EDCu;
    const uint32_t listEnd = 0x6B3EE4u, listLimit = 0x6B3EE0u, directPart = 0x6B4160u;
    const uint32_t kVu1 = 0x102u;
    // PS2RECOMP-QUIRK: the recompiler takes bc0f as never branching (CPCOND0 always true): no wait for the DMA
    auto sendHalf = [&](uint32_t bytes) // the half's bytes to the RAM buffer (as 0x22F4F8)
    {
        if ((g.ld32(kChcr) & 0x100u) != 0)
            g.st32(kPcr, 0x100);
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
    auto put = [&](uint32_t at, uint64_t lo, uint64_t hi) // sq
    {
        g.st64(at & ~0xFu, lo);
        g.st64((at & ~0xFu) + 8u, hi);
    };
    auto finish = [&](uint32_t v0)
    {
        std::memcpy(&ctx->r[16], &rdram[frame.at(0x10)], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };

    uint32_t quadwords = reg(ctx, 4);
    uint64_t now = sext(g.ld32(state));
    for (;;)
    {
        quadwords += 1;
        setReg64(ctx, 16, sext(quadwords)); // s0 (callees save it)
        const uint32_t bytes = quadwords << 4;
        if (now != 0)
        {
            uint32_t part = g.ld32(gp - 0x6F10u);
            if (now == kVu1)
            {
                const uint32_t at = g.ld32(write), used = at - g.ld32(half);
                if (g.ld32(ramBuffer) + used + bytes < g.ld32(bufferEnd))
                {
                    uint32_t ramNow;
                    if (used + bytes < 0x2001u) // fits in the half
                        ramNow = g.ld32(gp - 0x71C4u);
                    else
                    {
                        if (at != 0 && used != 0)
                            sendHalf(used);
                        ramNow = g.ld32(ramBuffer);
                    }
                    g.st32(gp - 0x7194u, ramNow + bytes + g.ld32(write) - g.ld32(half));
                    return finish(1);
                }
                setReg64(ctx, 4, sext(g.ld32(bufferEnd)));
                setReg64(ctx, 5, sext(bytes));
                setReg64(ctx, 6, sext(at));
                part = g.ld32(directPart);
            }
            if (part != 0) // end the GIF-direct chain and go on in VU1 mode
            {
                const uint32_t used = g.ld32(write) - g.ld32(gp - 0x71C8u);
                const uint32_t ramNow = g.ld32(ramBuffer);
                setReg64(ctx, 4, ~0x7Full);
                setReg64(ctx, 5, sext(bytes));
                setReg64(ctx, 6, sext(used));
                setReg64(ctx, 7, sext(ramNow));
                if (!(g.ld32(bufferEnd) < ((ramNow + used + 0xFFu) & ~0x7Fu) + bytes))
                {
                    uint32_t p;
                    if (static_cast<int64_t>(now) < 0) // close the open cnt tag
                    {
                        const uint32_t tagAt = g.ld32(cntTag);
                        const uint32_t qwc = ((ramNow - tagAt + used) >> 4) - 1u;
                        if (qwc == 0)
                            g.st32(ramBuffer, ramNow - 0x10u);
                        else
                            put(tagAt | 0x20000000u, 0x10000000ull | qwc, static_cast<uint64_t>(0x50000000u | qwc) << 32);
                        g.st32(cntTag, 0);
                        p = g.ld32(write);
                    }
                    else
                        p = g.ld32(gp - 0x6F44u);
                    put(p, 0x70000003ull, 0x5000000211000000ull);    // DMA end, 3 qw | VIF FLUSH, DIRECT 2
                    g.st32(write, p + 0x10u);
                    put(p + 0x10u, 0x1000000000008001ull, 0xEull);   // GIF tag: NLOOP 1, EOP, one A+D
                    g.st32(write, p + 0x20u);
                    put(p + 0x20u, 0, 0x7F);                         // A+D: 0 to register 0x7F
                    g.st32(write, p + 0x30u);
                    put(p + 0x30u, 0x13000000ull, 0x06000000ull);    // VIF FLUSHA, MSKPATH3
                    g.st32(write, p + 0x40u);
                    const uint32_t end = p + 0x40u;
                    const uint32_t sent = end != 0 ? end - g.ld32(half) : 0;
                    if (sent != 0)
                        sendHalf(sent);
                    const uint32_t chain = ((g.ld32(ramBuffer) + 0xCFu) & ~0x7Fu) - 0x10u;
                    const uint32_t partAt = g.ld32(directPart);
                    g.st32(write, chain);
                    g.st32(blockArea, chain + bytes);
                    put(partAt, (static_cast<uint64_t>(chain) << 32) | 0x20000000ull, 0); // DMA next
                    g.st32(state, kVu1);
                    g.st32(ramBuffer, g.ld32(write));
                    g.st32(gp - 0x6F44u, g.ld32(half));
                    return finish(1);
                }
            }
            call(rdram, ctx, runtime, 0x22DCE8u, {});
        }
        // a new block for the DMA list when it is full (as 0x22E3E0)
        const uint32_t end = g.ld32(listEnd);
        uint32_t area;
        setReg64(ctx, 5, sext(end));
        if (end != g.ld32(listLimit))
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
        setReg64(ctx, 6, sext(area));
        setReg64(ctx, 4, sext(area + 0x8Fu));
        if (area != 0)
        {
            const uint32_t start = (area + 0x8Fu) & ~0x7Fu;
            setReg64(ctx, 4, sext(start));
            if (!(g.ld32(bufferEnd) < start + ((quadwords - 1u) << 4))) // a new VU1 chain
            {
                const uint32_t chain = start - 0x10u;
                g.st32(blockArea, chain + bytes);
                g.st32(write, g.ld32(half));
                g.st32(state, kVu1);
                g.st32(0x6B3EE8u, chain);
                g.st32(gp - 0x71C4u, chain);
                return finish(1);
            }
        }
        if (g.ld32(0x6B3EC8u) < bytes + 0x130u)
            return finish(0);
        quadwords -= 1;
        setReg64(ctx, 16, sext(quadwords));
        call(rdram, ctx, runtime, 0x22E120u, {});
        now = sext(g.ld32(gp - 0x717Cu));
    }
}
