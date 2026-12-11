// 0x29F378 CallResetPointers(...): C++ library, a wrapper of ResetPointers (the game's daddu a2, a2, zero changes nothing): calls 0x2A2E48 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29F378, CallResetPointers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2A2E48u);
    ctx->pc = reg(ctx, 31);
}
