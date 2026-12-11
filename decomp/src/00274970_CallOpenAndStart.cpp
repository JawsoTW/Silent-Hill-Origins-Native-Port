// 0x274970 CallOpenAndStart(...): a wrapper of OpenAndStart: calls 0x274FD0 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x274970, CallOpenAndStart, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x274FD0u);
    ctx->pc = reg(ctx, 31);
}
