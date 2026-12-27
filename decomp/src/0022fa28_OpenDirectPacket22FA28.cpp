// 0x22FA28 OpenDirectPacket(restart, quadwords): starts a GIF-direct part of the DMA chain big enough for
// quadwords + 3. After 0x22EF58(0, 2) (0 back: return 0) it continues the open part (gp - 0x6F10, the game's
// 0x6B4160) when its room (gp - 0x719C minus it) still holds quadwords + 4, at that part + 0x10 (uncached bits
// cleared); else it reserves new space (0x22F778((quadwords + 3) * 16, 0); 0 back: return 0) and marks it
// (gp - 0x719C = gp - 0x71A0 | 0x30000000).
//   - With an open part at 0x6B4160 that one is closed: a VIF DIRECT tag (0x50000003 with the count at gp - 0x7C04
//     + 0x3F0) 0x30 bytes back, a GIF tag (NLOOP 0x40, A+D) and a DMA ref word to the new space, and gp - 0x6F10
//     moves 0x20 on. Else the new space goes to 0x6B3EEC.
//   - gp - 0x6F10 becomes the space | 0x30000000.
//   - Then the packet gets its opening quadwords from the templates at 0x703670...: with restart and a pending
//     tag (0x6B4164), that tag becomes the 0x703670 one (after waiting for the scratchpad DMA unless the tag is in
//     the scratchpad) and 0x703680 goes at 0x6B412C (the next write through gp - 0x6F44, the game's 0x6B412C);
//     else 0x703690 goes at 0x6B412C. Last 0x7036A0 at 0x6B412C, which becomes the pending tag. Returns 1.
#include "ps2x_decomp.h"
#include "ps2x_pkt_12408.h" // port 12408
#include <cstring>

PS2X_DECOMP(0x22FA28, OpenDirectPacket, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint32_t v0)
    {
        std::memcpy(&ctx->r[16], &rdram[frame.at(0x20)], 16);
        std::memcpy(&ctx->r[17], &rdram[frame.at(0x10)], 16);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        setReg64(ctx, 2, v0);
        ctx->pc = reg(ctx, 31);
    };
    auto put = [&](uint32_t at, uint64_t lo, uint64_t hi) // sq
    {
        g.st64(at & ~0xFu, lo);
        g.st64((at & ~0xFu) + 8u, hi);
    };
    auto copy = [&](uint32_t at, uint32_t from) { put(at, g.ld64(from), g.ld64(from + 8u)); };
    const uint32_t gp = reg(ctx, 28);
    const uint64_t restart = reg64(ctx, 4);
    const uint32_t quadwords = reg(ctx, 5);
    setReg64(ctx, 16, reg64(ctx, 5)); // s0 / s1 as the game keeps them (callees save them)
    setReg64(ctx, 17, reg64(ctx, 4));
    if (call(rdram, ctx, runtime, 0x22EF58u, {0u, 2u}) == 0)
        return finish(0);
    const uint32_t open = g.ld32(gp - 0x6F10u);
    uint32_t space;
    if (open != 0 && !(g.ld32(gp - 0x719Cu) - open < (quadwords + 4u) << 4))
        space = (open + 0x10u) & 0xCFFFFFFFu;
    else
    {
        space = call(rdram, ctx, runtime, 0x22F778u, {(quadwords + 3u) << 4, 0u});
        if (space == 0)
            return finish(0);
        g.st32(gp - 0x719Cu, g.ld32(gp - 0x71A0u) | 0x30000000u);
    }
    if (const uint32_t part = g.ld32(0x6B4160u); part != 0)
    {
        const uint64_t count = static_cast<uint64_t>(sext(g.ld32(gp - 0x7C04u) + 0x3F0u));
        put(part - 0x30u, (count << 32) | 0x50000003ull, 0);              // VIF DIRECT
        put(g.ld32(0x6B4160u), 0x1000000000000040ull, 0xE);              // GIF tag: NLOOP 0x40, one A+D
        const uint32_t next = g.ld32(0x6B4160u) + 0x10u;
        g.st32(0x6B4160u, next);
        put(next, (static_cast<uint64_t>(space) << 32) | 0x20000000ull, 0); // DMA ref to the space
        g.st32(gp - 0x6F10u, next + 0x10u);
    }
    else
        g.st32(0x6B3EECu, space);
    g.st32(gp - 0x6F10u, space | 0x30000000u);

    const uint32_t write = 0x6B412Cu, pending = 0x6B4164u;
    const uint32_t tag = g.ld32(pending);
    if (restart != 0 && tag != 0)
    {
        if (!ps2x_pkt_12408::insideHalves(tag) && (g.ld32(0x1000D000u) & 0x100u) != 0)
            g.st32(0x1000E020u, 0x100); // wait for the scratchpad DMA: CPCOND0 follows channel 8
        // PS2RECOMP-QUIRK: the recompiler takes bc0f as never branching (CPCOND0 always true): no wait
        copy(g.ld32(pending), 0x703670u);
        const uint32_t p = g.ld32(write);
        copy(p, 0x703680u);
        g.st32(gp - 0x6F44u, p + 0x10u);
    }
    else
    {
        const uint32_t p = g.ld32(write);
        copy(p, 0x703690u);
        g.st32(write, p + 0x10u);
    }
    copy(g.ld32(write), 0x7036A0u);
    const uint32_t last = g.ld32(write);
    g.st32(pending, last);
    g.st32(write, last + 0x10u);
    finish(1);
}
