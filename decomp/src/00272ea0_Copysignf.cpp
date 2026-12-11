// 0x272EA0 Copysignf(x f12, y f13): x with the sign of y (bit operations only), in f0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x272EA0, Copysignf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    uint32_t x, y;
    std::memcpy(&x, &ctx->f[12], 4);
    std::memcpy(&y, &ctx->f[13], 4);
    const uint32_t result = (x & 0x7FFFFFFFu) | (y & 0x80000000u);
    setReg(ctx, 4, 0x80000000u);
    setReg(ctx, 3, y & 0x80000000u);
    setReg(ctx, 2, 0x7FFFFFFFu);
    setReg(ctx, 5, result);
    std::memcpy(&ctx->f[0], &result, 4);
    ctx->pc = reg(ctx, 31);
}
