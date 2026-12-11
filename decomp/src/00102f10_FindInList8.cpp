// 0x102F10 FindInList8(obj, key): the first node of the list at obj+8 (next at +4) whose +0 is key (whole register
// compared), or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x102F10, FindInList8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t n = g.ld32(arg(ctx, 0) + 8); n != 0; n = g.ld32(n + 4))
        if (sext(g.ld32(n)) == reg64(ctx, 5))
            return ret(ctx, n);
    ret(ctx, 0);
}
