// 0x29B760 CallIoSetb(...): C++ library, a wrapper of IoSetb: calls 0x29CB80 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B760, CallIoSetb, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29CB80u);
    ctx->pc = reg(ctx, 31);
}
