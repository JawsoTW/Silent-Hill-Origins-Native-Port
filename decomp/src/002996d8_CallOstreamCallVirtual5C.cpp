// 0x2996D8 CallOstreamCallVirtual5C(...): C++ library, a wrapper of 0x299680: calls 0x299680 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2996D8, CallOstreamCallVirtual5C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x299680u);
    ctx->pc = reg(ctx, 31);
}
