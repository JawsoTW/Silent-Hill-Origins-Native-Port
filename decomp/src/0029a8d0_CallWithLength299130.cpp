// 0x29A8D0 CallWithLength299130(s): 0x299130(s, 0x1F8150(s)) (0x1F8150 = strlen).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29A8D0, CallWithLength299130, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t s = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x1F8150u);
    setReg64(ctx, 4, s);
    setReg64(ctx, 5, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x299130u);
    ctx->pc = reg(ctx, 31);
}
