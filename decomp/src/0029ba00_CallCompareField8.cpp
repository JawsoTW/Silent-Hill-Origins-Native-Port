// 0x29BA00 CallCompareField8(...): C++ library, a wrapper of CompareField8: calls 0x29D488 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BA00, CallCompareField8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29D488u);
    ctx->pc = reg(ctx, 31);
}
