// 0x29F438 ReturnUnlessCheck(x) (C++ library): returns x if 0x2A2B70(x) returns 0, else NULL.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29F438, ReturnUnlessCheck, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t x = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x2A2B70u);
    setReg64(ctx, 2, reg64(ctx, 2) != 0 ? 0 : x);
    ctx->pc = reg(ctx, 31);
}
