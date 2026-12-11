// 0x29B7A0 PassTo29CC08(...): calls 0x29CC08 with the same arguments and returns what it returns (its own stack frame
// only, so not a plain jump).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B7A0, PassTo29CC08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29CC08u);
    ctx->pc = reg(ctx, 31);
}
