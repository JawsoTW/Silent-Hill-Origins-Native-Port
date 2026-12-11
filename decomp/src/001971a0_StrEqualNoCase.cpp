// 0x1971A0 StrEqualNoCase(a, b): 1 when the two strings are the same with bit 0x20 of each character dropped
// (upper and lower case alike), else 0. As in the game: a space also matches a string's end (both are 0 without
// that bit), and the compare then goes on past it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1971A0, StrEqualNoCase, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    while (g.ld8(a) != 0 || g.ld8(b) != 0)
    {
        if ((g.ld8(a) & 0xDFu) != (g.ld8(b) & 0xDFu))
            return ret(ctx, 0);
        ++a;
        ++b;
    }
    ret(ctx, 1);
}
