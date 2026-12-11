// 0x272698 finite(x): 1 when the double x (64 bits in a0) is neither infinite nor a NaN, else 0 (newlib's, from the
// bits).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x272698, finite, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t hi = static_cast<uint32_t>(reg64(ctx, 4) >> 32);
    ret(ctx, ((hi & 0x7FFFFFFFu) + 0x80100000u) >> 31);
}
