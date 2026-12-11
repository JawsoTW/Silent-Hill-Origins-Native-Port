// 0x29F4C8 CallStreamCall321AD0(...): C++ library, a wrapper of StreamCall321AD0: calls 0x2A3690 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29F4C8, CallStreamCall321AD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2A3690u);
    ctx->pc = reg(ctx, 31);
}
