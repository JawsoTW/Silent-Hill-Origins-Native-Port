// 0x2F8F48 ResetIpuChannels (dec): +0x828 = 1, +0x1C0 = 0; with interrupts off and DMA suspended stops the IPU DMA channels and the
// 0x1000D400 channel, clears all three counts, resets the IPU, then goes on to 0x302F00(0, 0)
#include "decomp_d.h"

PS2X_DECOMP(0x2F8F48, ResetIpuChannels, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    const uint32_t dec = arg(ctx, 0);
    const uint32_t kIpuCtrl = 0x10002010u, kFromChcr = 0x1000B000u, kFromQwc = 0x1000B020u, kToChcr = 0x1000B400u,
                   kToQwc = 0x1000B420u, kEnabler = 0x1000F520u, kEnablew = 0x1000F590u;
    g.st32(dec + 0x828, 1);
    g.st32(dec + 0x1C0, 0);
    const uint32_t wasOn = jal(rdram, ctx, runtime, 0x326E90u);
    setReg(ctx, 6, kEnabler); // left in a2 / a3 / t0 for the next function
    setReg(ctx, 7, kEnablew);
    setReg(ctx, 8, 0x10000u);
    g.st32(kEnablew, g.ld32(kEnabler) | 0x10000u);
    g.st32(kFromChcr, 0);
    g.st32(kToChcr, 0);
    g.st32(0x1000D400u, 0);
    g.st32(kEnablew, g.ld32(kEnabler) & ~0x10000u);
    if (wasOn != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    g.st32(kFromQwc, 0);
    g.st32(kToQwc, 0);
    g.st32(0x1000D420u, 0);
    g.st32(kIpuCtrl, 0x40000000u);
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 0);
    tailJump(ctx, 0x302F00u);
}
