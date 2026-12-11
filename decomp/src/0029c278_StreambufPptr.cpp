// 0x29C278 StreambufPptr(sb) (C++ library, streambuf): pptr(): _IO_write_ptr (the word at +0x14).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C278, StreambufPptr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x14u));
}
