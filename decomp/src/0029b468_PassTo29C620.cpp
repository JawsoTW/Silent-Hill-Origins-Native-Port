// 0x29B468 PassTo29C620(...): C++ library, a streambuf wrapper: calls 0x29C620 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B468, PassTo29C620, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29C620u);
    ctx->pc = reg(ctx, 31);
}
