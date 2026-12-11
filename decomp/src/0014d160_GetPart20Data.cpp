// 0x14D160 GetPart20Data(obj): (obj->+0x20->+4) + 0x10, or 0 when +0x20 is 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14D160, GetPart20Data, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 0x20);
    if (p == 0)
        return ret(ctx, 0);
    ret(ctx, g.ld32(p + 4) + 0x10);
}
