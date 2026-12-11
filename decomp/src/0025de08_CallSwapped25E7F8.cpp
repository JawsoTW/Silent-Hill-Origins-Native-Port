// 0x25DE08 CallSwapped25E7F8(a, b): a callback adaptor: calls 0x25E7F8(b, a) and returns a.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25DE08, CallSwapped25E7F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5);
    setReg64(ctx, 4, b);
    setReg64(ctx, 5, a);
    call(rdram, ctx, runtime, 0x25E7F8u);
    setReg64(ctx, 2, a);
    ctx->pc = reg(ctx, 31);
}
