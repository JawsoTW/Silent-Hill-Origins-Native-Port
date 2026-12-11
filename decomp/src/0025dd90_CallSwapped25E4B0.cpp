// 0x25DD90 CallSwapped25E4B0(a, b): a callback adaptor: calls 0x25E4B0(b, a) and returns a.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25DD90, CallSwapped25E4B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5);
    setReg64(ctx, 4, b);
    setReg64(ctx, 5, a);
    call(rdram, ctx, runtime, 0x25E4B0u);
    setReg64(ctx, 2, a);
    ctx->pc = reg(ctx, 31);
}
