// 0x29C250 StreambufEpptr(sb) (C++ library, streambuf): epptr(): _IO_write_end (the word at +0x18).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C250, StreambufEpptr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x18u));
}
