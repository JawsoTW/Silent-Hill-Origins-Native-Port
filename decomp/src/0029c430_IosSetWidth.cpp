// 0x29C430 IosSetWidth(ios, width) (C++ library): width(w), sets _width (+8) and returns the old one.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C430, IosSetWidth, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0);
    const uint32_t old = g.ld32(ios + 8u);
    g.st32(ios + 8u, arg(ctx, 1));
    return ret(ctx, old);
}
