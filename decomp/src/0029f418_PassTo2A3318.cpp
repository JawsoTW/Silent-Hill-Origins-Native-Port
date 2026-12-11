// 0x29F418 PassTo2A3318(...): C++ library, a wrapper: calls 0x2A3318 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29F418, PassTo2A3318, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2A3318u);
    ctx->pc = reg(ctx, 31);
}
