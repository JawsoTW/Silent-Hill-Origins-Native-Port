// 0x29C490 IosSetPrecision(ios, n) (C++ library): precision(n), stores n & 0xFFFF as the word _precision (+0x1C);
// returns the low halfword of the old one.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C490, IosSetPrecision, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0);
    const uint32_t n = arg(ctx, 1) & 0xFFFFu;
    setReg(ctx, 5, n);
    const uint32_t old = g.ld16(ios + 0x1Cu);
    g.st32(ios + 0x1Cu, n);
    return ret(ctx, old);
}
