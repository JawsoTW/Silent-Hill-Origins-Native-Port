// 0x2F97B8 PauseIpuDma (): with interrupts off and DMA suspended clears the start bit (8) of both IPU DMA channels, then clears
// their counts and runs 0x302FE0; returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2F97B8, PauseIpuDma, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    const uint32_t kIpuCtrl = 0x10002010u, kFromChcr = 0x1000B000u, kFromQwc = 0x1000B020u, kToChcr = 0x1000B400u,
                   kToQwc = 0x1000B420u, kEnabler = 0x1000F520u, kEnablew = 0x1000F590u;
    const uint32_t wasOn = jal(rdram, ctx, runtime, 0x326E90u);
    g.st32(kEnablew, g.ld32(kEnabler) | 0x10000u);
    g.st32(kFromChcr, g.ld32(kFromChcr) & 0xFFFFFEFFu);
    g.st32(kToChcr, g.ld32(kToChcr) & 0xFFFFFEFFu);
    g.st32(kEnablew, g.ld32(kEnabler) & ~0x10000u);
    if (wasOn != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    g.st32(kFromQwc, 0);
    g.st32(kToQwc, 0);
    jal(rdram, ctx, runtime, 0x302FE0u);
    ret(ctx, 1);
}
