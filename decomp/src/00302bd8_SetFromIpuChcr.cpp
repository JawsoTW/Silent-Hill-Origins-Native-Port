// 0x302BD8 SetFromIpuChcr (value): with interrupts off (0x326E90) and DMA held (D_ENABLEW = D_ENABLER | 0x10000), writes value to
// the channel's CHCR (0x1000B000), lets DMA go again, then interrupts back on (tail jump to 0x326EE0) when they were
#include "decomp_d.h"

PS2X_DECOMP(0x302BD8, SetFromIpuChcr, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    uint64_t wasOn;
    {
        const Frame frame(ctx, 0x20);
        jal(rdram, ctx, runtime, 0x326E90u);
        wasOn = reg64(ctx, 2);
        g.st32(0x1000F590u, g.ld32(0x1000F520u) | 0x10000u); // D_ENABLEW = D_ENABLER | suspend
        g.st32(0x1000B000u, value);
        g.st32(0x1000F590u, g.ld32(0x1000F520u) & 0xFFFEFFFFu);
    }
    setReg(ctx, 4, 0x1000B000u);
    setReg(ctx, 5, 0xFFFEFFFFu);
    setReg(ctx, 6, 0x1000F520u);
    setReg(ctx, 7, 0x1000F590u);
    setReg(ctx, 8, 0x10000u);
    if (wasOn != 0)
    {
        tailJump(ctx, 0x326EE0u);
        return;
    }
    retVoid(ctx);
}
