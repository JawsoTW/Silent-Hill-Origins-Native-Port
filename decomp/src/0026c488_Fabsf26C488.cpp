// 0x26C488 Fabsf26C488(x) (C library fabsf): x with its sign bit cleared, done on the bits (v0 keeps the mask
// 0x7FFFFFFF, v1 the result bits, as the game leaves them).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x26C488, Fabsf26C488, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    uint32_t bits;
    std::memcpy(&bits, &ctx->f[12], 4);
    bits &= 0x7FFFFFFFu;
    std::memcpy(&ctx->f[0], &bits, 4);
    setReg(ctx, 3, bits);
    setReg(ctx, 2, 0x7FFFFFFF);
    ctx->pc = reg(ctx, 31);
}
