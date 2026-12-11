// 0x29BE28 CallSwapped29EF40(a, b, ...) (C++ library): calls 0x29EF40(b, a, ...) and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BE28, CallSwapped29EF40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5);
    setReg64(ctx, 4, b);
    setReg64(ctx, 5, a);
    call(rdram, ctx, runtime, 0x29EF40u);
    ctx->pc = reg(ctx, 31);
}
