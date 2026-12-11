// 0x29C040 StreambufSaveEnd(sb) (C++ library, streambuf): _IO_save_end, the end of the save area (the word at +0x2C).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C040, StreambufSaveEnd, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x2Cu));
}
