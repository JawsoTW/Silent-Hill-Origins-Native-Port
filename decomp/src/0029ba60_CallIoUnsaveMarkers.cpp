// 0x29BA60 CallIoUnsaveMarkers(...): C++ library, a wrapper of IoUnsaveMarkers: calls 0x29D558 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BA60, CallIoUnsaveMarkers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29D558u);
    ctx->pc = reg(ctx, 31);
}
