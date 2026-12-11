// 0x1FF338 ListHasItem(item, list): 1 when item is the +8 of a node of the list (*list, chained by +0), else 0; 0 also
// when *list is the empty marker at 0x701A70.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FF338, ListHasItem, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0);
    uint32_t node = g.ld32(arg(ctx, 1));
    if (node == g.ld32(0x701A70u))
        return ret(ctx, 0);
    for (node = g.ld32(node); node != 0; node = g.ld32(node))
        if (g.ld32(node + 8) == item)
            return ret(ctx, 1);
    ret(ctx, 0);
}
