// 0x29C0E8 StreambufShortbuf(sb) (C++ library): the address of the one-byte _shortbuf (+0x4B) used when unbuffered.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C0E8, StreambufShortbuf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, arg(ctx, 0) + 0x4Bu);
}
