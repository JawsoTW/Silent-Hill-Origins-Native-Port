// 0x29C330 Call29B3C8With1() (C++ library): calls 0x29B3C8(1) and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C330, Call29B3C8With1, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 4, 1);
    call(rdram, ctx, runtime, 0x29B3C8u);
    ctx->pc = reg(ctx, 31);
}
