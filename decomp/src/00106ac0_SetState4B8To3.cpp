// 0x106AC0 SetState4B8To3(obj): obj+0x4B8 = 3; returns 3.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x106AC0, SetState4B8To3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x4B8, 3);
    ret(ctx, 3);
}
