// 0x141010 AddIfFlag20_141010(item, list): when item->+0x18 is set and has bit 0x20 in its +8, item goes into
// the next slot of list (a count at +0 and up to 10 slots from +4; the count goes up even when the slots are full);
// returns item
#include "ps2x_decomp.h"

PS2X_DECOMP(0x141010, AddIfFlag20_141010, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0), list = arg(ctx, 1);
    const uint32_t part = g.ld32(item + 0x18);
    if (part != 0 && (g.ld32(part + 8) & 0x20) != 0)
    {
        const int32_t n = static_cast<int32_t>(g.ld32(list));
        if (n < 10)
            g.st32(list + 4 + 4 * n, item);
        g.st32(list, g.ld32(list) + 1);
    }
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
