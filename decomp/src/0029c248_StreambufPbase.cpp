// 0x29C248 StreambufPbase(sb) (C++ library, streambuf): pbase(): _IO_write_base (the word at +0x10).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C248, StreambufPbase, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x10u));
}
