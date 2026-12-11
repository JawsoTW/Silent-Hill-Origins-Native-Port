// 0x29C4B8 IosFlags(ios) (C++ library): flags(), the 64-bit _flags (+0x10).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C4B8, IosFlags, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 2, g.ld64(arg(ctx, 0) + 0x10u));
    return retVoid(ctx);
}
