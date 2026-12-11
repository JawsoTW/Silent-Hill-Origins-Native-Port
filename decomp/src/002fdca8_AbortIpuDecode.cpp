// 0x2FDCA8 AbortIpuDecode (dec): reports 0x6B0780 (0x2FDD70), sends command 2 to the IPU thread ([dec +0x868], 0x2F99A8), resets
// the IPU, sends command 3, then with interrupts off and DMA suspended stops the from-IPU channel and clears its count
#include "decomp_d.h"

PS2X_DECOMP(0x2FDCA8, AbortIpuDecode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x40);
    const uint32_t sp = reg(ctx, 29), dec = arg(ctx, 0);
    const uint32_t kIpuCtrl = 0x10002010u, kFromChcr = 0x1000B000u, kFromQwc = 0x1000B020u, kToChcr = 0x1000B400u,
                   kToQwc = 0x1000B420u, kEnabler = 0x1000F520u, kEnablew = 0x1000F590u;
    jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B0780u});
    g.st32(sp, 2);
    jal(rdram, ctx, runtime, 0x2F99A8u, {g.ld32(dec + 0x868), sp});
    g.st32(kIpuCtrl, 0x40000000u);
    g.st32(sp, 3);
    jal(rdram, ctx, runtime, 0x2F99A8u, {g.ld32(dec + 0x868), sp});
    const uint32_t wasOn = jal(rdram, ctx, runtime, 0x326E90u);
    g.st32(kEnablew, g.ld32(kEnabler) | 0x10000u);
    g.st32(kFromChcr, 0);
    g.st32(kEnablew, g.ld32(kEnabler) & ~0x10000u);
    if (wasOn != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    g.st32(kFromQwc, 0);
    ret(ctx, kFromQwc); // v0 is left holding the register address
}
