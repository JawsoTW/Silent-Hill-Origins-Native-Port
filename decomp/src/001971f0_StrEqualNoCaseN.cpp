// 0x1971F0 StrEqualNoCaseN(a, b, n): StrEqualNoCase for at most the first n characters (n = 0: 1).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1971F0, StrEqualNoCaseN, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t a = arg(ctx, 0), b = arg(ctx, 1), n = arg(ctx, 2);
    for (; n != 0; --n, ++a, ++b)
    {
        if (g.ld8(a) == 0 && g.ld8(b) == 0)
            break;
        if ((g.ld8(a) & 0xDFu) != (g.ld8(b) & 0xDFu))
            return ret(ctx, 0);
    }
    ret(ctx, 1);
}
