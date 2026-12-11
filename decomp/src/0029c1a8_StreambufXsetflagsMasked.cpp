// 0x29C1A8 StreambufXsetflagsMasked(sb, flags, mask) (C++ library): xsetflags(f, mask), _flags = (_flags & ~mask) |
// (f & mask); returns the new flags.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C1A8, StreambufXsetflagsMasked, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0), mask = arg(ctx, 2);
    const uint32_t bits = arg(ctx, 1) & mask;
    setReg(ctx, 3, ~mask);
    setReg(ctx, 5, bits);
    const uint32_t flags = (g.ld32(sb) & ~mask) | bits;
    g.st32(sb, flags);
    return ret(ctx, flags);
}
