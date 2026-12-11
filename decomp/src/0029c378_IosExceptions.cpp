// 0x29C378 IosExceptions(ios) (C++ library): exceptions(), the byte _exceptions (+0x1B).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C378, IosExceptions, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld8(arg(ctx, 0) + 0x1Bu));
}
