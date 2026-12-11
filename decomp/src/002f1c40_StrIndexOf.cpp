// 0x2F1C40 StrIndexOf(s, c): the index of the first c (a char) in the string s, or -1. c = 0 finds the end.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2F1C40, StrIndexOf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    const int8_t c = static_cast<int8_t>(arg(ctx, 1));
    uint32_t p = s;
    while (g.ld8(p) != 0 && static_cast<int8_t>(g.ld8(p)) != c)
        ++p;
    ret(ctx, static_cast<int8_t>(g.ld8(p)) == c ? p - s : 0xFFFFFFFFu);
}
