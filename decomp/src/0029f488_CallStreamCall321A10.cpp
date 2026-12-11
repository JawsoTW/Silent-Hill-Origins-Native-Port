// 0x29F488 CallStreamCall321A10(...): C++ library, a wrapper of StreamCall321A10: calls 0x2A3670 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29F488, CallStreamCall321A10, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2A3670u);
    ctx->pc = reg(ctx, 31);
}
