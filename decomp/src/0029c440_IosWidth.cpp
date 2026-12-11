// 0x29C440 IosWidth(ios) (C++ library): width(), _width (+8).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C440, IosWidth, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 8u));
}
