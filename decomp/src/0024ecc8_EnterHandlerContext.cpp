// 0x24ECC8 EnterHandlerContext(x, offset): sets the handler block offset (0x6B3F80) to offset, resets the four
// handlers to their defaults (0x24E940 SetHandlers4 with all NULL), counts one level up in 0x6B3F84 and returns x.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24ECC8, EnterHandlerContext, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t x = reg64(ctx, 4);
    g.st32(0x6B3F80u, arg(ctx, 1));
    call(rdram, ctx, runtime, 0x24E940u, {0u, 0u, 0u, 0u});
    const uint32_t count = g.ld32(0x6B3F84u) + 1u;
    setReg(ctx, 3, count);
    g.st32(0x6B3F84u, count);
    setReg(ctx, 1, 0x6B0000u);
    setReg64(ctx, 2, x);
    ctx->pc = reg(ctx, 31);
}
