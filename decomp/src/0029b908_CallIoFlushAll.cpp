// 0x29B908 CallIoFlushAll(...): C++ library, a wrapper of IoFlushAll: calls 0x29D270 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B908, CallIoFlushAll, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29D270u);
    ctx->pc = reg(ctx, 31);
}
