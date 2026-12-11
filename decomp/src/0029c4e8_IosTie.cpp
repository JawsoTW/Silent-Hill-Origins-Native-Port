// 0x29C4E8 IosTie(ios) (C++ library): tie(), _tie (+4).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C4E8, IosTie, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 4u));
}
