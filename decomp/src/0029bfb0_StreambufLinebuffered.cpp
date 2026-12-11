// 0x29BFB0 StreambufLinebuffered(sb) (C++ library, streambuf): 1 when _flags has _IO_LINE_BUF (0x200) set, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BFB0, StreambufLinebuffered, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, (g.ld32(arg(ctx, 0)) >> 9) & 1u);
}
