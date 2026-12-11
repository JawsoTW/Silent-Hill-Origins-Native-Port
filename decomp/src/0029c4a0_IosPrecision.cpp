// 0x29C4A0 IosPrecision(ios) (C++ library): precision(), _precision (+0x1C).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C4A0, IosPrecision, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x1Cu));
}
