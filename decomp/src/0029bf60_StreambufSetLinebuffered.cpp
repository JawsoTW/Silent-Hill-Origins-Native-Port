// 0x29BF60 StreambufSetLinebuffered(sb, on) (C++ library): linebuffered(on), sets or clears _flags bit 0x200; returns
// the new flags.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BF60, StreambufSetLinebuffered, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    uint32_t flags = g.ld32(sb);
    if (arg(ctx, 1) != 0)
        flags |= 0x200u;
    else
    {
        setReg(ctx, 3, ~0x200u);
        flags &= ~0x200u;
    }
    g.st32(sb, flags);
    return ret(ctx, flags);
}
