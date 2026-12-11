// 0x295BB0 DmaSendGifPacket295BB0(packet): sends a GS packet on DMA channel 2 (GIF) in normal mode. Waits for the
// channel to finish (0x1000000 polls; then prints the message at 0x6AD3C0 and returns -1), QWC = the first tag's
// count (packet's first doubleword & 0x7FFF) + 1, MADR = the packet (scratchpad addresses 0x7xxxxxxx get the SPR
// bit 0x80000000), CHCR = 0x101 (start, from memory). Returns 0.
#include "ps2x_decomp.h"

namespace ps2x_decomp
{
    // port 5534 (ps2x_decomp.cpp): pollStop that also works inside an interrupt handler
    void pollStopAnyDepth(uint8_t *rdram, R5900Context *ctx, PS2Runtime *rt);
}

PS2X_DECOMP(0x295BB0, DmaSendGifPacket295BB0, ps2x_decomp::Calls)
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
    const uint32_t kChcr = 0x1000A000u, kMadr = 0x1000A010u, kQwc = 0x1000A020u;
    const uint32_t packet = arg(ctx, 0);
    if (g.ld32(kChcr) & 0x100u)
    {
        uint32_t count = 0;
        do
        {
            const bool out = count > 0x1000000u;
            count++;
            if (out)
            {
                setReg64(ctx, 5, 0x1000000u);
                setReg64(ctx, 6, reg64(ctx, 4));
                call(rdram, ctx, runtime, 0x323AF0u, {0x6AD3C0u});
                return finish(0xFFFFFFFFFFFFFFFFull);
            }
            pollStopAnyDepth(rdram, ctx, runtime); // port 5534: the clock and the DMA end go on meanwhile
        } while (g.ld32(kChcr) & 0x100u);
    }
    g.st32(kQwc, static_cast<uint32_t>(g.ld64(packet) & 0x7FFFu) + 1u);
    if ((packet & 0x70000000u) == 0x70000000u)
        g.st32(kMadr, (packet & 0x0FFFFFFFu) | 0x80000000u);
    else
        g.st32(kMadr, packet & 0x0FFFFFFFu);
    g.st32(kChcr, 0x101u);
    return finish(0);
}
