// 0x29C220 StreambufBase(sb) (C++ library, streambuf): base(): _IO_buf_base (the word at +0x1C).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C220, StreambufBase, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x1Cu));
}
