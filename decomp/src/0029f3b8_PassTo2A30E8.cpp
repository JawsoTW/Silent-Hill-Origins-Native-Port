// 0x29F3B8 PassTo2A30E8(...): calls 0x2A30E8 with the same arguments and returns what it returns (its own stack frame
// only, so not a plain jump).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29F3B8, PassTo2A30E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2A30E8u);
    ctx->pc = reg(ctx, 31);
}
