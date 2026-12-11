// 0x1A92D0 Get10_1A92D0(obj): obj+0x10.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A92D0, Get10_1A92D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 0x10u));
}
