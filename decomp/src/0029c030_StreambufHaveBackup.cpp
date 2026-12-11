// 0x29C030 StreambufHaveBackup(sb) (C++ library): have_backup(), 1 when there is a save area (+0x24 not null).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C030, StreambufHaveBackup, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x24u) != 0 ? 1u : 0u);
}
