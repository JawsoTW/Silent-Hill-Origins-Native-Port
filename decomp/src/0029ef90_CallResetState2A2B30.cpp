// 0x29EF90 CallResetState2A2B30(...): C++ library, a wrapper of ResetState2A2B30: calls 0x2A2B30 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29EF90, CallResetState2A2B30, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2A2B30u);
    ctx->pc = reg(ctx, 31);
}
