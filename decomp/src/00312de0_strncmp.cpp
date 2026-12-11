// 0x312DE0 strncmp(a, b, n): strcmp for at most the first n characters (0 when they match). newlib's.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x312DE0, strncmp, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1), n = arg(ctx, 2);
    for (uint32_t i = 0; i < n; ++i)
    {
        const uint32_t ca = g.ld8(a + i), cb = g.ld8(b + i);
        if (ca != cb)
            return ret(ctx, ca - cb);
        if (ca == 0)
            break;
    }
    ret(ctx, 0);
}
