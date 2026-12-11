// 0x29BF88 StreambufSetUnbuffered(sb, on) (C++ library): unbuffered(on), sets or clears _flags bit 0x2; returns
// the new flags.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BF88, StreambufSetUnbuffered, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    uint32_t flags = g.ld32(sb);
    if (arg(ctx, 1) != 0)
        flags |= 0x2u;
    else
    {
        setReg(ctx, 3, ~0x2u);
        flags &= ~0x2u;
    }
    g.st32(sb, flags);
    return ret(ctx, flags);
}
