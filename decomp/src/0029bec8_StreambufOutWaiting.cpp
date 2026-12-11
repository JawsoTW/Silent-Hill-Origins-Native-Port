// 0x29BEC8 StreambufOutWaiting(sb) (C++ library, streambuf): out_waiting(), pptr - pbase: the word at +0x14 minus the word at +0x10.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BEC8, StreambufOutWaiting, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const uint32_t start = g.ld32(sb + 0x10u);
    setReg(ctx, 3, start);
    return ret(ctx, g.ld32(sb + 0x14u) - start);
}
