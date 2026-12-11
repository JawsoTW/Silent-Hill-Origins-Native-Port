// 0x29C1D8 StreambufSetXflags(sb, flags) (C++ library): xflags(f), sets _flags and returns the old ones.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C1D8, StreambufSetXflags, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const uint32_t old = g.ld32(sb);
    g.st32(sb, arg(ctx, 1));
    return ret(ctx, old);
}
