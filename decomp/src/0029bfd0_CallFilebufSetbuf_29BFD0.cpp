// 0x29BFD0 CallFilebufSetbuf_29BFD0(...): C++ library, a wrapper of FilebufSetbuf (twin of 0x29B740): calls 0x29E8A8 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BFD0, CallFilebufSetbuf_29BFD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29E8A8u);
    ctx->pc = reg(ctx, 31);
}
