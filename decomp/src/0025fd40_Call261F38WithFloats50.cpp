// 0x25FD40 Call261F38WithFloats50(dst, src): 0x261F38(dst, src + 0x10) with f12 / f13 = the floats at src + 0x50 /
// src + 0x54; returns dst.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25FD40, Call261F38WithFloats50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    ctx->f[13] = g.ldf(src + 0x54u);
    ctx->f[12] = g.ldf(src + 0x50u);
    setReg(ctx, 5, src + 0x10u);
    call(rdram, ctx, runtime, 0x261F38u);
    return ret(ctx, dst);
}
