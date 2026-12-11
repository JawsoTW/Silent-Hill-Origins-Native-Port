// 0x29A670 PassTo297A28_29A670(...): C++ library, an istream wrapper (twin): calls 0x297A28 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29A670, PassTo297A28_29A670, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x297A28u);
    ctx->pc = reg(ctx, 31);
}
