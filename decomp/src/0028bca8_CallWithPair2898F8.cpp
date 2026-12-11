// 0x28BCA8 CallWithPair2898F8(a, unused, pair): calls 0x2898F8(a, pair[0], pair[1]) and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x28BCA8, CallWithPair2898F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t pair = arg(ctx, 2);
    setReg(ctx, 2, pair);
    setReg(ctx, 6, g.ld32(pair + 4u));
    setReg(ctx, 5, g.ld32(pair));
    call(rdram, ctx, runtime, 0x2898F8u);
    ctx->pc = reg(ctx, 31);
}
