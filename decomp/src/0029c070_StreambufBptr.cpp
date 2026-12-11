// 0x29C070 StreambufBptr(sb) (C++ library, streambuf): Bptr(): _IO_backup_base (the word at +0x28).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C070, StreambufBptr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x28u));
}
