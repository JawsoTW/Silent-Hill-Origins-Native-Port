// 0x24A4A8 GetIfCountSet24A4A8(pair {items, count}): items when count (+4) is non-zero, else NULL.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24A4A8, GetIfCountSet24A4A8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    if (g.ld32(p + 4u) == 0)
        return ret(ctx, 0);
    return ret(ctx, g.ld32(p));
}
