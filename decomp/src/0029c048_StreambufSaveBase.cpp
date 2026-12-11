// 0x29C048 StreambufSaveBase(sb) (C++ library, streambuf): _IO_save_base, the start of the save area (the word at +0x24).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C048, StreambufSaveBase, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x24u));
}
