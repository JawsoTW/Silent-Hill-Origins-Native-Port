// 0x2961F8 Call295EF8NoFlags(a, b): 0x295EF8(a, b, 0) and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2961F8, Call295EF8NoFlags, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg64(ctx, 6, 0);
    call(rdram, ctx, runtime, 0x295EF8u);
    ctx->pc = reg(ctx, 31);
}
