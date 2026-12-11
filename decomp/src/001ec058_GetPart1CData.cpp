// 0x1EC058 GetPart1CData(obj): (obj->+0x1C->+4) + 0x10, or 0 when either is 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EC058, GetPart1CData, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 0x1C);
    if (p == 0)
        return ret(ctx, 0);
    const uint32_t q = g.ld32(p + 4);
    ret(ctx, q == 0 ? 0 : q + 0x10);
}
