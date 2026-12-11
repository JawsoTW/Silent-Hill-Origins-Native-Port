// 0x29BE08 CallStreambufSbumpc(...): C++ library, a wrapper of StreambufSbumpc: calls 0x29EEF8 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BE08, CallStreambufSbumpc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29EEF8u);
    ctx->pc = reg(ctx, 31);
}
