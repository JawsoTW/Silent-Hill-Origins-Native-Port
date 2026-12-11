// 0x29A900 CallOstreamPrintInt_29A900(...): C++ library, ostream operator<<(int) for another int type: calls 0x298E18 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29A900, CallOstreamPrintInt_29A900, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x298E18u);
    ctx->pc = reg(ctx, 31);
}
