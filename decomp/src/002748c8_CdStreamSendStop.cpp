// 0x2748C8 CdStreamSendStop(file): for a buffered disc file that is reading ahead (+0x30 set and state +0x38 == 3),
// tells the IOP module to stop: first waits for the last command's DMA (its id at gp-0x7078, 0x3216C0
// sceSifDmaStat until it goes negative) and forgets it, then puts the file id byte (+0x64) | 0x100 in the command
// packet at 0x7055C0 (+0xC) and sends it (0x324118 sceSifSendCmd(4, packet, 0x10, 0, 0, 0)) until that gives a DMA
// id, which is kept at gp-0x7078. Returns 1, or 0 when the file was not reading ahead.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2748C8, CdStreamSendStop, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kPacket = 0x7055C0u;
    const uint32_t file = arg(ctx, 0);
    const uint32_t lastDma = reg(ctx, 28) - 0x7078u;
    if (g.ld32(file + 0x30u) == 0 || g.ld32(file + 0x38u) != 3u)
        return ret(ctx, 0);
    if (g.ld32(lastDma) != 0)
    {
        while (static_cast<int32_t>(call(rdram, ctx, runtime, 0x3216C0u, {g.ld32(lastDma)})) >= 0)
        {
        }
        g.st32(lastDma, 0);
    }
    g.st32(kPacket + 0xCu, g.ld8(file + 0x64u) | 0x100u);
    uint32_t dma;
    do
    {
        dma = call(rdram, ctx, runtime, 0x324118u, {4, kPacket, 0x10u, 0, 0, 0});
        g.st32(lastDma, dma);
    } while (dma == 0);
    return ret(ctx, 1);
}
