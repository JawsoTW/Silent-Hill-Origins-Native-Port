// 0x297748 DmaChannelClearStr297748(chcr): with interrupts off (0x326E90; 0x326EE0 turns them back on if they were
// on), suspends DMA (D_ENABLEW = D_ENABLER | 0x10000 unless already suspended), clears the STR bit (0x100) of *chcr,
// then writes the old D_ENABLER back. Reads D_CTRL on the way (unused). Returns the old *chcr.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x297748, DmaChannelClearStr297748, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 16));
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 17));
    st<uint64_t>(rdram, frame.at(0x20), reg64(ctx, 31));
    const uint32_t chcr = arg(ctx, 0);
    setReg64(ctx, 17, reg64(ctx, 4));
    call(rdram, ctx, runtime, 0x326E90u, {});
    const uint64_t wasOn = reg64(ctx, 2);
    const uint32_t enabler = g.ld32(0x1000F520u);
    if ((enabler & 0x10000u) == 0)
        g.st32(0x1000F590u, enabler | 0x10000u);
    const uint32_t ctrl = g.ld32(0x1000E000u);
    const uint32_t old = g.ld32(chcr);
    setReg64(ctx, 16, sext(old));
    g.st32(chcr, old & 0xFFFFFEFFu);
    g.st32(0x1000F590u, enabler);
    if (wasOn != 0)
    {
        // what the game has in a0-a3 here
        setReg64(ctx, 4, sext(old & 0xFFFFFEFFu));
        setReg64(ctx, 5, sext(ctrl));
        setReg64(ctx, 6, sext(enabler));
        setReg64(ctx, 7, wasOn);
        call(rdram, ctx, runtime, 0x326EE0u);
    }
    setReg64(ctx, 2, sext(old));
    setReg64(ctx, 16, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 17, ld<uint64_t>(rdram, frame.at(0x10)));
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x20)));
    ctx->pc = reg(ctx, 31);
}
