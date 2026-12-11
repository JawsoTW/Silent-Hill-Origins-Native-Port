// 0x29C1C8 StreambufXsetflags(sb, flags) (C++ library): xsetflags(f), _flags |= f; returns the new flags.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C1C8, StreambufXsetflags, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const uint32_t flags = g.ld32(sb) | arg(ctx, 1);
    g.st32(sb, flags);
    return ret(ctx, flags);
}
