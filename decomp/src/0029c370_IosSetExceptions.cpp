// 0x29C370 IosSetExceptions(ios, mask) (C++ library): exceptions(mask), stores the byte _exceptions (+0x1B).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C370, IosSetExceptions, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st8(arg(ctx, 0) + 0x1Bu, static_cast<uint8_t>(arg(ctx, 1)));
    return retVoid(ctx);
}
