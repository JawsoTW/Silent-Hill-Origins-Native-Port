// 0x302CC8 SaveIpuState (state): stops DMA to the IPU (0x302C50(1)) and saves its MADR, TADR, QWC and CHCR at state +0..+0xC,
// waits for the IPU output FIFO (IPU_CTRL & 0xF0) to empty, stops DMA from the IPU (0x302BD8(0)), then saves its MADR,
// QWC and CHCR, IPU_BP and IPU_CTRL at +0x10..+0x20; returns IPU_CTRL
#include "decomp_d.h"

PS2X_DECOMP(0x302CC8, SaveIpuState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t state = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    jal(rdram, ctx, runtime, 0x302C50u, {1});
    g.st32(state, g.ld32(0x1000B410u));
    g.st32(state + 4, g.ld32(0x1000B430u));
    g.st32(state + 8, g.ld32(0x1000B420u));
    g.st32(state + 0xC, g.ld32(0x1000B400u));
    while ((g.ld32(0x10002010u) & 0xF0u) != 0)
    {
        pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
    }
    setReg(ctx, 5, 0x1000B400u);
    setReg(ctx, 6, 0x1000B430u);
    setReg(ctx, 7, 0x10002010u);
    jal(rdram, ctx, runtime, 0x302BD8u, {0});
    g.st32(state + 0x10, g.ld32(0x1000B010u));
    g.st32(state + 0x14, g.ld32(0x1000B020u));
    g.st32(state + 0x18, g.ld32(0x1000B000u));
    g.st32(state + 0x1C, g.ld32(0x10002020u));
    const uint32_t ctrl = g.ld32(0x10002010u);
    g.st32(state + 0x20, ctrl);
    ret(ctx, ctrl);
}
