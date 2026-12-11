// 0x29F398 PassTo29F7F0(...): C++ library, a wrapper: calls 0x29F7F0 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29F398, PassTo29F7F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29F7F0u);
    ctx->pc = reg(ctx, 31);
}
