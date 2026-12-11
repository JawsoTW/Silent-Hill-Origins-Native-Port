// 0x29C218 StreambufEbuf(sb) (C++ library, streambuf): ebuf(): _IO_buf_end (the word at +0x20).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C218, StreambufEbuf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x20u));
}
