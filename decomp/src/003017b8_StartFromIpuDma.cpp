// 0x3017B8 StartFromIpuDma (addr, size): with interrupts off, DMA channel 8 (from IPU) gets MADR = addr's physical address (top
// nibble 7, the scratchpad, kept as bit 31), QWC = size / 16 and CHCR = 0x100 (start); interrupts back on (tail jump
// to 0x326EE0) when they were
#include "decomp_d.h"

PS2X_DECOMP(0x3017B8, StartFromIpuDma, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t addr = arg(ctx, 0), size = arg(ctx, 1);
    uint64_t wasOn;
    {
        const Frame frame(ctx, 0x30);
        jal(rdram, ctx, runtime, 0x326E90u);
        wasOn = reg64(ctx, 2);
        const uint32_t madr = (addr >> 28) == 7 ? (addr & 0x0FFFFFFFu) | 0x80000000u : addr & 0x0FFFFFFFu;
        g.st32(0x1000B010u, madr);
        g.st32(0x1000B020u, static_cast<uint32_t>(static_cast<int32_t>(size) >> 4));
        g.st32(0x1000B000u, 0x100);
    }
    setReg(ctx, 4, static_cast<uint32_t>(static_cast<int32_t>(size) >> 4));
    setReg64(ctx, 5, wasOn);
    setReg(ctx, 2, 0x1000B000u);
    setReg(ctx, 3, 0x100);
    if (wasOn != 0)
    {
        tailJump(ctx, 0x326EE0u);
        return;
    }
    retVoid(ctx);
}
