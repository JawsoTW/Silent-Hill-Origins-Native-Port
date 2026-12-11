// 0x256498 Call256250With1(a): returns 0x256250(a, 1).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x256498, Call256250With1, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x256250u, {arg(ctx, 0), 1u});
    ctx->pc = reg(ctx, 31);
}
