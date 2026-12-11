// 0x29B4F8 CallStreambufUflow(...): C++ library, a wrapper of StreambufUflow: calls 0x29CC78 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B4F8, CallStreambufUflow, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29CC78u);
    ctx->pc = reg(ctx, 31);
}
