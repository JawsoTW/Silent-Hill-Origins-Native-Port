// 0x29BFF0 CallIoSeekoff_29BFF0(...): C++ library, a wrapper of IoSeekoff (twin of 0x29B858): calls 0x29E808 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BFF0, CallIoSeekoff_29BFF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29E808u);
    ctx->pc = reg(ctx, 31);
}
