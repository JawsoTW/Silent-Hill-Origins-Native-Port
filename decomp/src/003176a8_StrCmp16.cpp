// 0x3176A8 StrCmp16(a, b): compares two strings of 16-bit characters (wcscmp): the difference of the first pair that
// differs, or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x3176A8, StrCmp16, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    for (;;)
    {
        if (g.ld16(a) == 0 && g.ld16(b) == 0)
            return ret(ctx, 0);
        const uint32_t ca = g.ld16(a), cb = g.ld16(b);
        if (ca != 0)
            a += 2;
        if (cb != 0)
            b += 2;
        if (ca != cb)
            return ret(ctx, ca - cb);
    }
}
