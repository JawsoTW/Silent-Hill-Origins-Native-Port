// 0x25E020 CheckedCall25F9B0(a, b, c): a callback adaptor: returns a if 0x25F9B0(a, c) succeeds (non-NULL), else NULL.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25E020, CheckedCall25F9B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t a = reg64(ctx, 4);
    setReg64(ctx, 5, reg64(ctx, 6));
    call(rdram, ctx, runtime, 0x25F9B0u);
    setReg64(ctx, 2, reg64(ctx, 2) == 0 ? 0 : a);
    ctx->pc = reg(ctx, 31);
}
