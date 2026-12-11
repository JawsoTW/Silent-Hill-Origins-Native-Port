// 0x29BED8 StreambufInAvail(sb) (C++ library, streambuf): in_avail(), egptr - gptr: the word at +0x8 minus the word at +0x4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BED8, StreambufInAvail, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const uint32_t start = g.ld32(sb + 0x4u);
    setReg(ctx, 3, start);
    return ret(ctx, g.ld32(sb + 0x8u) - start);
}
