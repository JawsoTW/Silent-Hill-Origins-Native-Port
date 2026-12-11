// 0x29C010 StreambufPutMode(sb) (C++ library): put_mode(), _flags & _IO_CURRENTLY_PUTTING (0x800).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C010, StreambufPutMode, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0)) & 0x800u);
}
