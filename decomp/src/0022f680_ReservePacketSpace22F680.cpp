// 0x22F680 ReservePacketSpace22F680(size, waitScratch): rounds size up to 64 bytes (128 above 0x7F) and returns how
// much room the packet buffer has below its end (0x6B3ED8, rounded down the same way) after it. If that room is
// above the minimum (0x6B3EDC, unsigned), the end is copied to 0x6B3ED0, the room to gp - 0x7198, and the room is
// returned. Else, when the rounded size + 0xC0 is more than the buffer size (0x6B3EC8) it returns 0; otherwise it
// lets the GS drain (0x22E120) and tries again. With waitScratch, each try first waits for a running
// scratchpad-to-RAM DMA (channel 8 CHCR STR bit): D_PCR = 0x100, then until CPCOND0.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x22F680, ReservePacketSpace22F680, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[16], 16);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    uint32_t size = reg(ctx, 4);
    const uint64_t waitScratch = reg64(ctx, 5);
    setReg64(ctx, 16, reg64(ctx, 4)); // s0 / s1 as the game keeps them (the callee saves them)
    setReg64(ctx, 17, reg64(ctx, 5));
    uint32_t result;
    for (;;)
    {
        if (waitScratch != 0 && (g.ld32(0x1000D000u) & 0x100u) != 0) // D8_CHCR STR
        {
            g.st32(0x1000E020u, 0x100); // D_PCR: CPCOND0 follows channel 8
            // PS2RECOMP-QUIRK: the recompiler takes bc0f as never branching (CPCOND0 always true), so the wait for
            // the DMA to end is skipped here.
        }
        const uint32_t align = size > 0x7Fu ? 0x7Fu : 0x3Fu;
        const uint32_t end = g.ld32(0x6B3ED8u);
        size = (size + align) & ~align;
        setReg64(ctx, 16, sext(size));
        const uint32_t room = (end & ~align) - size;
        if (g.ld32(0x6B3EDCu) < room)
        {
            g.st32(0x6B3ED0u, end);
            g.st32(reg(ctx, 28) - 0x7198u, room);
            result = room;
            break;
        }
        if (g.ld32(0x6B3EC8u) < size + 0xC0u)
        {
            result = 0;
            break;
        }
        call(rdram, ctx, runtime, 0x22E120u, {});
    }
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x20)], 16);
    std::memcpy(&ctx->r[17], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, sext(result));
    ctx->pc = reg(ctx, 31);
}
