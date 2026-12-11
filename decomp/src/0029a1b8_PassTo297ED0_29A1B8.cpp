// 0x29A1B8 PassTo297ED0_29A1B8(...): C++ library, an istream operator>> wrapper: calls 0x297ED0 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29A1B8, PassTo297ED0_29A1B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x297ED0u);
    ctx->pc = reg(ctx, 31);
}
