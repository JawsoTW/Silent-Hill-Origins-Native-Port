// 0x1A9590 FindById16At0(list, id): the node of the list (*list, chained by +0x18) whose +0 points to the 16-bit id,
// or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A9590, FindById16At0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t e = g.ld32(arg(ctx, 0)); e != 0; e = g.ld32(e + 0x18))
        if (g.ld16(g.ld32(e)) == reg64(ctx, 5))
            return ret(ctx, e);
    ret(ctx, 0);
}
