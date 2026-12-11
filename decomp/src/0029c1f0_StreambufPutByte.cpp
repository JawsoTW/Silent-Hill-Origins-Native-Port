// 0x29C1F0 StreambufPutByte(sb, c) (C++ library): stores c at pptr (+0x14) and moves pptr on by one, without a
// room check; returns the new pptr.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C1F0, StreambufPutByte, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sb = arg(ctx, 0);
    const uint32_t pptr = g.ld32(sb + 0x14u);
    g.st8(pptr, static_cast<uint8_t>(arg(ctx, 1)));
    g.st32(sb + 0x14u, pptr + 1u);
    return ret(ctx, pptr + 1u);
}
