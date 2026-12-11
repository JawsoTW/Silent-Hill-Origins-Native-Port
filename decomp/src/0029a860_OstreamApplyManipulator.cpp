// 0x29A860 OstreamApplyManipulator(s, manipulator) (C++ library, ostream << / >> an ios manipulator): calls manipulator(the stream's ios at
// s+0) and returns s.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29A860, OstreamApplyManipulator, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t s = reg64(ctx, 4);
    setReg(ctx, 4, g.ld32(static_cast<uint32_t>(s)));
    call(rdram, ctx, runtime, arg(ctx, 1));
    setReg64(ctx, 2, s);
    ctx->pc = reg(ctx, 31);
}
