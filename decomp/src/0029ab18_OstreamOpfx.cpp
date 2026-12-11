// 0x29AB18 OstreamOpfx(stream) (C++ library): ostream's output prefix: 0 when the stream's state (ios +0x1A) isn't
// good; else flushes the tied ostream (ios +4, 0x299680) if any and returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29AB18, OstreamOpfx, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t ios = g.ld32(arg(ctx, 0));
    setReg(ctx, 4, ios);
    if (g.ld8(ios + 0x1Au) != 0)
        return ret(ctx, 0);
    const uint32_t tie = g.ld32(ios + 4u);
    setReg(ctx, 4, tie);
    if (tie != 0)
        call(rdram, ctx, runtime, 0x299680u);
    return ret(ctx, 1);
}
