// 0x29BA20 CallStreamTell(...): C++ library, a wrapper of StreamTell: calls 0x29D498 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BA20, CallStreamTell, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29D498u);
    ctx->pc = reg(ctx, 31);
}
