// 0x272890 isnan(x): 1 when the double x (a 64-bit register) is a NaN, else 0. newlib's.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x272890, isnan, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint64_t x = reg64(ctx, 4);
    const uint32_t lo = static_cast<uint32_t>(x), hi = static_cast<uint32_t>(x >> 32);
    const uint32_t t = (hi & 0x7FFFFFFFu) | ((lo | (0u - lo)) >> 31);
    ret(ctx, (0x7FF00000u - t) >> 31);
}
