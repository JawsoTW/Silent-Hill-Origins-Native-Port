// 0x29C4D8 IosSetTie(ios, stream) (C++ library): tie(os), sets _tie (+4) and returns the old one.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C4D8, IosSetTie, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ios = arg(ctx, 0);
    const uint32_t old = g.ld32(ios + 4u);
    g.st32(ios + 4u, arg(ctx, 1));
    return ret(ctx, old);
}
