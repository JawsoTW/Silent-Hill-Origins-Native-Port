// 0x29F468 CallForwardField38To321968(...): C++ library, a wrapper of ForwardField38To321968: calls 0x2A3648 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29F468, CallForwardField38To321968, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2A3648u);
    ctx->pc = reg(ctx, 31);
}
