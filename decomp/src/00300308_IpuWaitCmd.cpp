// 0x300308 IpuWaitCmd (dec): reads IPU_CMD until its busy bit (63, tested as bit 31) clears or the IPU sees an end of code
// (IPU_CTRL bit 14), keeping its input fed meanwhile (every 0x1F5th try a reload); +0x82C = 0; returns IPU_CMD
#include "decomp_d.h"

PS2X_DECOMP(0x300308, IpuWaitCmd, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    // the IPU input check: with fewer than 32 bits in the FIFO for a command that reads it (0x2/0x3/0x4 << 28) and
    // the to-IPU DMA idle (QWC 0x1000B420), the input callback 0x2F9A20 refills it; so does every 0x1F5th try. When the
    // callback fails (+0x878), 0x2FDC08 and stop
    auto feed = [&](uint32_t &tries) -> bool {
        const uint32_t bp = g.ld32(0x10002020u);
        const uint32_t cmd = g.ld32(dec + 0x82C);
        const uint32_t have = ((bp & 0xFF00u) >> 1) + ((bp & 0x30000u) >> 9) - (bp & 0x7Fu);
        auto refill = [&]() {
            setReg(ctx, 5, cmd);
            setReg(ctx, 6, tries);
            setReg(ctx, 7, 0x30000u);
            jal(rdram, ctx, runtime, 0x2F9A20u, {g.ld32(dec + 0x868)});
            tries = 0;
            return g.ld32(dec + 0x878) != 0;
        };
        if ((cmd == 0x20000000u || cmd == 0x30000000u || cmd == 0x40000000u) && have < 0x20 && g.ld32(0x1000B420u) == 0)
            if (refill())
                return false;
        const bool early = static_cast<int32_t>(tries) < 0x1F5;
        ++tries;
        if (!early && refill())
            return false;
        return true;
    };
    auto fail = [&]() {
        setReg(ctx, 6, 0);
        jal(rdram, ctx, runtime, 0x2FDC08u);
        g.st32(dec + 0x82C, 0);
    };
    uint32_t tries = 0;
    setReg(ctx, 6, 0);
    uint64_t result = g.ld64(0x10002000u);
    // PS2RECOMP-QUIRK: bgez / bgezl on this 64-bit register test only its low 32 bits here; the real EE tests all 64
    while (static_cast<int32_t>(result) < 0 && (g.ld32(0x10002010u) & 0x4000u) == 0)
    {
        pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
        if (!feed(tries))
        {
            fail();
            setReg64(ctx, 2, result);
            retVoid(ctx);
            return;
        }
        result = g.ld64(0x10002000u);
    }
    g.st32(dec + 0x82C, 0);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
