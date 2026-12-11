// 0x3001A0 IpuSync (dec): while the IPU is busy (IPU_CTRL bit 31) without an end of code (bit 14), keeps its input fed (see
// the feed check, every 0x1389th try a reload); then +0x82C = 0
#include "decomp_d.h"

PS2X_DECOMP(0x3001A0, IpuSync, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    const Frame frame(ctx, 0xA0);
    // the IPU input check: with fewer than 32 bits in the FIFO for a command that reads it (0x2/0x3/0x4 << 28) and
    // the to-IPU DMA idle (QWC 0x1000B420), the input callback 0x2F9A20 refills it; so does every 0x1389th try. When the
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
        const bool early = static_cast<int32_t>(tries) < 0x1389;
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
    uint32_t ctrl = g.ld32(0x10002010u) & 0x80004000u;
    setReg(ctx, 5, 0x80004000u);
    setReg(ctx, 6, 0);
    if (ctrl != 0x80000000u)
    {
        g.st32(dec + 0x82C, 0);
        setReg(ctx, 2, 0x80000000u);
        retVoid(ctx);
        return;
    }
    uint32_t tries = 0;
    while (ctrl == 0x80000000u)
    {
        if (!feed(tries))
        {
            fail();
            retVoid(ctx);
            return;
        }
        ctrl = g.ld32(0x10002010u) & 0x80004000u;
    }
    g.st32(dec + 0x82C, 0);
    setReg(ctx, 2, ctrl);
    retVoid(ctx);
}
