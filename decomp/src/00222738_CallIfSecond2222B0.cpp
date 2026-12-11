// 0x222738 CallIfSecond2222B0(a, b): 0 when b is 0, else whatever 0x2222B0(a, b) returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x222738, CallIfSecond2222B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    if (reg64(ctx, 5) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x2222B0u); // a0, a1 go through as they are
    ctx->pc = reg(ctx, 31);
}
