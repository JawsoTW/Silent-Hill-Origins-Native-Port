// 0x299818 StreamCall29EF40(s) (C++ library): calls 0x29EF40(0, the streambuf of the stream's ios (s+0, then +0))
// and returns s.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x299818, StreamCall29EF40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t s = reg64(ctx, 4);
    const uint32_t ios = g.ld32(static_cast<uint32_t>(s));
    setReg(ctx, 2, ios);
    call(rdram, ctx, runtime, 0x29EF40u, {0u, g.ld32(ios)});
    setReg64(ctx, 2, s);
    ctx->pc = reg(ctx, 31);
}
