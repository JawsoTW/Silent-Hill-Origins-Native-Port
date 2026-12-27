// 0x22F4F8 SendFullPacketHalf(): the PS2 driver builds packets in one of two 8 KB scratchpad halves
// (0x6B3EA8 the half's start, 0x6B412C the write pointer). When something was written, it waits for the last
// scratchpad-to-RAM DMA (channel 8), clears its D_STAT bit and sends the bytes to the RAM buffer at 0x6B3EAC
// (D8_SADR = the half, D8_MADR = 0x6B3EAC, D8_QWC = bytes / 16, D8_CHCR = 0x100 start). A pending pointer into that
// half (0x6B4164, a scratchpad address) is moved to where it lands in RAM (uncached, | 0x20000000). Then the RAM
// buffer moves on by the bytes sent and the other half becomes current. Ends by waiting for the DMA again.
#include "ps2x_decomp.h"
#include "ps2x_pkt_12408.h" // port 12408

PS2X_DECOMP(0x22F4F8, SendFullPacketHalf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kChcr = 0x1000D000u, kMadr = 0x1000D010u, kQwc = 0x1000D020u, kSadr = 0x1000D080u;
    const uint32_t kPcr = 0x1000E020u, kStat = 0x1000E010u;
    const uint32_t half = 0x6B3EA8u, ramBuffer = 0x6B3EACu, write = 0x6B412Cu, pending = 0x6B4164u;
    // a running channel 8: CPCOND0 follows it (D_PCR), wait until it ends
    // PS2RECOMP-QUIRK: the recompiler takes bc0f as never branching (CPCOND0 always true): no wait
    auto waitScratchDma = [&]()
    {
        if ((g.ld32(kChcr) & 0x100u) == 0)
            return false;
        g.st32(kPcr, 0x100);
        return true;
    };
    const uint32_t at = g.ld32(write);
    const uint32_t bytes = at != 0 ? at - g.ld32(half) : 0;
    if (bytes != 0)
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
            ramBufferNow = g.ld32(reg(ctx, 28) - 0x71C4u); // the game's gp - 0x71C4 is 0x6B3EAC too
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
    }
    setReg64(ctx, 2, waitScratchDma() ? kPcr : 0x10000000u); // v0 as the register address math leaves it
    ctx->pc = reg(ctx, 31);
}
