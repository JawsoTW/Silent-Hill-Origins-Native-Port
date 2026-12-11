// 0x180740 FindById3389EC(id): the first item of the list at 0x3389EC (nodes {item, next}) whose +0x34 is id (whole
// register compared), or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x180740, FindById3389EC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t n = g.ld32(0x3389ECu); n != 0; n = g.ld32(n + 4))
    {
        const uint32_t item = g.ld32(n);
        if (item != 0 && sext(g.ld32(item + 0x34)) == reg64(ctx, 4))
            return ret(ctx, g.ld32(n));
    }
    ret(ctx, 0);
}
