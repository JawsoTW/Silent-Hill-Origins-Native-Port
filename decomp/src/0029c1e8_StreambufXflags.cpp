// 0x29C1E8 StreambufXflags(sb) (C++ library, streambuf): xflags(): the _flags word (the word at +0x0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C1E8, StreambufXflags, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x0u));
}
