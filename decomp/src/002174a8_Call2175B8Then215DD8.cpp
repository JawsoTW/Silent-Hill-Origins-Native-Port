// 0x2174A8 Call2175B8Then215DD8(a, b, x f12, y f13): 0x2175B8(a, b, x, y), then returns 0x215DD8(a, b, x, y).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2174A8, Call2175B8Then215DD8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5);
    const float x = ctx->f[12], y = ctx->f[13];
    call(rdram, ctx, runtime, 0x2175B8u);
    setReg64(ctx, 4, a);
    setReg64(ctx, 5, b);
    ctx->f[12] = x;
    ctx->f[13] = y;
    call(rdram, ctx, runtime, 0x215DD8u);
    retVoid(ctx);
}
