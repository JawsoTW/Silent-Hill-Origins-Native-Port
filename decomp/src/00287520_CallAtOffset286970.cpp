// 0x287520 CallAtOffset286970(object, offset, ...): calls 0x286970 on object + offset (the other arguments as given)
// and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x287520, CallAtOffset286970, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 4, arg(ctx, 0) + arg(ctx, 1));
    call(rdram, ctx, runtime, 0x286970u);
    ctx->pc = reg(ctx, 31);
}
