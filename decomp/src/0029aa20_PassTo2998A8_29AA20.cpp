// 0x29AA20 PassTo2998A8_29AA20(...): C++ library, an ostream operator<< wrapper (twin): calls 0x2998A8 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29AA20, PassTo2998A8_29AA20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x2998A8u);
    ctx->pc = reg(ctx, 31);
}
