// 0x297358 DmaReset297358(enable): sceDmaReset. Returns the old D_CTRL DMAE bit. For each of the 10 channels whose
// "in use" word at 0x6AD790 is set, clears its CHCR / MADR / TADR / ASR0 / ASR1 / SADR (+0 / +0x10 / +0x30 / +0x40
// / +0x50 / +0x80 of its registers, from the table at 0x680388). D_STAT = 0xFF1F, then D_STAT &= 0xFF1F0000, then
// a zeroed environment (0x2972F8) goes to 0x297438 (sceDmaPutEnv); enable == 1 sets DMAE in D_CTRL again.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x297358, DmaReset297358, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x50);
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 16));
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 17));
    st<uint64_t>(rdram, frame.at(0x40), reg64(ctx, 31));
    const uint32_t sp = frame.at(0);
    const uint64_t enable = reg64(ctx, 4);
    setReg64(ctx, 16, enable);
    const uint32_t oldOn = g.ld32(0x1000E000u) & 1u;
    setReg64(ctx, 17, oldOn);
    for (uint32_t ch = 0; ch < 10u; ++ch)
    {
        if (g.ld32(0x6AD790u + 4u * ch) == 0)
            continue;
        const uint32_t regs = g.ld32(0x680388u + 4u * ch);
        static const uint32_t kOffsets[6] = {0x80u, 0u, 0x30u, 0x10u, 0x50u, 0x40u};
        for (uint32_t o : kOffsets)
            g.st32(regs + o, 0);
    }
    g.st32(0x1000E010u, 0xFF1Fu);
    g.st32(0x1000E010u, g.ld32(0x1000E010u) & 0xFF1F0000u);
    setReg64(ctx, 6, sext(0xFF1F0000u)); // what the game has in a2 for the clear
    call(rdram, ctx, runtime, 0x2972F8u, {sp, 0x14u});
    call(rdram, ctx, runtime, 0x297438u, {sp});
    if (enable == 1)
        g.st32(0x1000E000u, g.ld32(0x1000E000u) | 1u);
    setReg64(ctx, 2, oldOn);
    setReg64(ctx, 16, ld<uint64_t>(rdram, frame.at(0x20)));
    setReg64(ctx, 17, ld<uint64_t>(rdram, frame.at(0x30)));
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x40)));
    ctx->pc = reg(ctx, 31);
}
