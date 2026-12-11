// 0x29B898 CallStreambufSungetc(...): C++ library, a wrapper of StreambufSungetc: calls 0x29D1B0 with the same arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B898, CallStreambufSungetc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x29D1B0u);
    ctx->pc = reg(ctx, 31);
}
