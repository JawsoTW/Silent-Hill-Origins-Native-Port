// 0x29B4A8 CallFilebufReleaseBuffer(...): C++ library, a wrapper of FilebufReleaseBuffer: calls 0x29C7B8 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B4A8, CallFilebufReleaseBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29C7B8u);
    ctx->pc = reg(ctx, 31);
}
