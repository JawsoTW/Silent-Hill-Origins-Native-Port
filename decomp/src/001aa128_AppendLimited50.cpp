// 0x1AA128 AppendLimited50(obj, value): adds value to the array at obj+0 (count at +0xC8) while it has fewer than 50;
// returns 1, or 0 when full.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AA128, AppendLimited50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t n = g.ld32(obj + 0xC8);
    if (n >= 50)
        return ret(ctx, 0);
    g.st32(obj + (n << 2), arg(ctx, 1));
    g.st32(obj + 0xC8, n + 1);
    ret(ctx, 1);
}
