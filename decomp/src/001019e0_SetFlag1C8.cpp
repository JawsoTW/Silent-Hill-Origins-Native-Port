// 0x1019E0 SetFlag1C8(obj): obj+0x1C8 = 1; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1019E0, SetFlag1C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x1C8, 1);
    ret(ctx, 1);
}
