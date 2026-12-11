// 0x294DC0 GsSyncPath294DC0(mode, timeout): sceGsSyncPath. mode != 0: returns which paths are busy, as bits:
// 1 DMA channel 1 (VIF1) running, 2 channel 2 (GIF) running, 4 VIF1 busy (VIF1_STAT & 0x1F000003), 8 VU1 running
// (VPU_STAT & 0x100), 0x10 GIF busy (GIF_STAT & 0xC00). mode 0: waits for each of those in turn to clear, with one
// count over all the waits (the timeout argument is not used: the limit is 0x1000000); returns 0, or on a timeout
// prints which one did not finish and the DMA / VIF / GIF registers (0x323AF0) and returns -1.
#include "ps2x_decomp.h"

namespace ps2x_decomp
{
    // port 5534 (ps2x_decomp.cpp): pollStop that also works inside an interrupt handler
    void pollStopAnyDepth(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt);
}

PS2X_DECOMP(0x294DC0, GsSyncPath294DC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x10);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    auto finish = [&](uint64_t v0) {
        setReg64(ctx, 2, v0);
        setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
        ctx->pc = reg(ctx, 31);
    };
    const uint32_t kD1Chcr = 0x10009000u, kD2Chcr = 0x1000A000u, kVif1Stat = 0x10003C00u, kGifStat = 0x10003020u;
    auto vpuStat = [&]() { return ctx->vu0_vpu_stat; };
    const uint32_t mode = arg(ctx, 0);
    if (mode != 0)
    {
        uint32_t busy = (g.ld32(kD1Chcr) & 0x100u) != 0 ? 1u : 0u;
        if (g.ld32(kD2Chcr) & 0x100u)
            busy |= 2u;
        if (g.ld32(kVif1Stat) & 0x1F000003u)
            busy |= 4u;
        if (vpuStat() & 0x100u)
            busy |= 8u;
        if (g.ld32(kGifStat) & 0xC00u)
            busy |= 0x10u;
        return finish(busy);
    }
    uint32_t count = 0;
    // one wait: true when it timed out (the count goes up once more on the way out, as in the game)
    auto wait = [&](auto busy) {
        if (!busy())
            return false;
        do
        {
            const bool out = count > 0x1000000u;
            count++;
            if (out)
                return true;
            pollStopAnyDepth(rdram, ctx, runtime); // port 5534: the clock and the DMA / GS ends go on meanwhile
        } while (busy());
        return false;
    };
    uint32_t message = 0;
    if (wait([&] { return (g.ld32(kD1Chcr) & 0x100u) != 0; }))
        message = 0x6AD060u; // DMA ch.1 (VIF1)
    else if (wait([&] { return (g.ld32(kD2Chcr) & 0x100u) != 0; }))
        message = 0x6AD140u; // DMA ch.2 (GIF)
    else if (setReg64(ctx, 6, 0x1000000u), wait([&] { return (g.ld32(kVif1Stat) & 0x1F000003u) != 0; }))
        message = 0x6AD170u; // VIF1
    else if (wait([&] {
                 setReg64(ctx, 6, sext(vpuStat()));
                 return (vpuStat() & 0x100u) != 0;
             }))
        message = 0x6AD1A0u; // VU1
    else if (wait([&] { return (g.ld32(kGifStat) & 0xC00u) != 0; }))
        message = 0x6AD1C8u; // GIF
    if (message == 0)
    {
        setReg64(ctx, 5, count);
        return finish(0);
    }
    call(rdram, ctx, runtime, 0x323AF0u, {message, count});
    static const uint32_t kDump[10][2] = {
        {0x6AD090u, 0x10009000u}, {0x6AD0A0u, 0x10009030u}, {0x6AD0B0u, 0x10009010u}, {0x6AD0C0u, 0x10009020u},
        {0x6AD0D0u, 0x1000A000u}, {0x6AD0E0u, 0x1000A030u}, {0x6AD0F0u, 0x1000A010u}, {0x6AD100u, 0x1000A020u},
        {0x6AD110u, 0x10003C00u}, {0x6AD128u, 0x10003020u}};
    for (const auto &d : kDump)
        call(rdram, ctx, runtime, 0x323AF0u, {d[0], g.ld32(d[1])});
    return finish(0xFFFFFFFFFFFFFFFFull);
}
