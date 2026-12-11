// 0x2FDC08 StopIpu (): with interrupts off and DMA suspended stops both IPU DMA channels (CHCR 0x1000B000 / 0x1000B400 = 0),
// then clears their counts (QWC) and resets the IPU (0x10002010 = 0x40000000)
#include "decomp_d.h"

PS2X_DECOMP(0x2FDC08, StopIpu, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    const uint32_t kIpuCtrl = 0x10002010u, kFromChcr = 0x1000B000u, kFromQwc = 0x1000B020u, kToChcr = 0x1000B400u,
                   kToQwc = 0x1000B420u, kEnabler = 0x1000F520u, kEnablew = 0x1000F590u;
    const uint32_t wasOn = jal(rdram, ctx, runtime, 0x326E90u);
    g.st32(kEnablew, g.ld32(kEnabler) | 0x10000u);
    g.st32(kFromChcr, 0);
    g.st32(kToChcr, 0);
    g.st32(kEnablew, g.ld32(kEnabler) & ~0x10000u);
    if (wasOn != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    g.st32(kFromQwc, 0);
    g.st32(kToQwc, 0);
    g.st32(kIpuCtrl, 0x40000000u);
    ret(ctx, 0x40000000u); // v0 is left holding the reset value
}
