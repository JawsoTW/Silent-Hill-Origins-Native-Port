// 0x197160 StrEqual(a, b): 1 when the two strings are the same, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x197160, StrEqual, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    while (g.ld8(a) != 0 || g.ld8(b) != 0)
    {
        if (g.ld8(a) != g.ld8(b))
            return ret(ctx, 0);
        ++a;
        ++b;
    }
    ret(ctx, 1);
}
