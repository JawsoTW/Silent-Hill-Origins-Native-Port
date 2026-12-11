// 0x15CDD8 SetFlag34(obj): obj+0x34 = 1; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15CDD8, SetFlag34, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x34, 1);
    ret(ctx, 1);
}
