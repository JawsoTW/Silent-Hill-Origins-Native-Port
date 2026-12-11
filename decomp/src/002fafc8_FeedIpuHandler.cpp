// 0x2FAFC8 FeedIpuHandler (channel, transfer): the to-IPU DMA interrupt handler (channel 4): acknowledges it (D_STAT = 0x10); with
// quadwords left in transfer (+0 count, +4 address) starts the next piece (0xFFFF at most, then +4 moves on 0xFFFF0 bytes within
// the physical range), else the rest and +0 = 0; returns 0 to go on (1 when nothing was left)
#include "decomp_d.h"

PS2X_DECOMP(0x2FAFC8, FeedIpuHandler, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t transfer = arg(ctx, 1);
    g.st32(0x1000E010u, 0x10);
    const uint32_t left = g.ld32(transfer);
    if (left == 0)
    {
        ctx->cop0_status |= 0x10000; // sync; ei
        ret(ctx, 1);
        return;
    }
    if (left > 0xFFFF)
    {
        g.st32(0x1000B410u, g.ld32(transfer + 4));
        g.st32(0x1000B420u, 0xFFFF);
        g.st32(0x1000B400u, 0x101);
        g.st32(transfer, g.ld32(transfer) - 0xFFFF);
        g.st32(transfer + 4, (g.ld32(transfer + 4) + 0xFFFF0u) & 0x0FFFFFFFu);
    }
    else
    {
        g.st32(0x1000B410u, g.ld32(transfer + 4));
        g.st32(0x1000B420u, g.ld32(transfer));
        g.st32(0x1000B400u, 0x101);
        g.st32(transfer, 0);
    }
    ctx->cop0_status |= 0x10000; // sync; ei
    ret(ctx, 0);
}
