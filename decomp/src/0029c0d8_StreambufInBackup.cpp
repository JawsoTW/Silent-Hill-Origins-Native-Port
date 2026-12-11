// 0x29C0D8 StreambufInBackup(sb) (C++ library): in_backup(), _flags & _IO_IN_BACKUP (0x100).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C0D8, StreambufInBackup, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0)) & 0x100u);
}
