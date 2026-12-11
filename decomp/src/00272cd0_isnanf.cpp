// 0x272CD0 isnanf(x in f12): 1 when x is a NaN, else 0 (newlib's __isnanf, from the bits).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x272CD0, isnanf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    uint32_t bits;
    std::memcpy(&bits, &ctx->f[12], 4);
    ret(ctx, (0x7F800000u - (bits & 0x7FFFFFFFu)) >> 31);
}
