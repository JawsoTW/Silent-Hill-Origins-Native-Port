// 0x23A508 RestartDrawing23A508(): with the drawing started (gp - 0x7BB4), waits for the GS (0x294D28(0), then
// 0x294DC0(1, 0) until it returns 0: the libgraph sync calls), clears DMA channels 1 and 2's interrupt bits
// (D_STAT = 6), empties the queue (0x247440), resets the draw state (0x2381E0) and starts again (0x22FC60). The
// flag becomes whether that start returned 0, and is returned. Without it: 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x23A508, RestartDrawing23A508, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x10);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t started = reg(ctx, 28) - 0x7BB4u;
    uint64_t result = 0;
    if (g.ld32(started) != 0)
    {
        call(rdram, ctx, runtime, 0x294D28u, {0u});
        while (call(rdram, ctx, runtime, 0x294DC0u, {1u, 0u}) != 0)
        {
        }
        g.st32(0x1000E010u, 6); // D_STAT
        call(rdram, ctx, runtime, 0x247440u, {});
        call(rdram, ctx, runtime, 0x2381E0u, {});
        call(rdram, ctx, runtime, 0x22FC60u, {});
        result = reg64(ctx, 2) == 0 ? 1 : 0;
        g.st32(started, static_cast<uint32_t>(result));
    }
    setReg64(ctx, 2, result);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
