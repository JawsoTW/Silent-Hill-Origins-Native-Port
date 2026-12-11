// 0x31287C strcmp(a, b): 0 when the strings match, else the first differing character of a minus b's (as unsigned
// bytes; the end of a string counts as 0). newlib's.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x31287C, strcmp, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    while (g.ld8(a) != 0 && g.ld8(a) == g.ld8(b))
    {
        ++a;
        ++b;
    }
    ret(ctx, static_cast<uint32_t>(g.ld8(a)) - g.ld8(b));
}
