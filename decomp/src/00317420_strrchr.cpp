// 0x317420 strrchr(s, c): the address of the last character c in the string (c = 0: its ending 0), or 0. newlib's.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x317420, strrchr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t s = arg(ctx, 0), last = 0;
    const int8_t c = static_cast<int8_t>(arg(ctx, 1));
    for (; g.ld8(s) != 0; ++s)
        if (static_cast<int8_t>(g.ld8(s)) == c)
            last = s;
    ret(ctx, c == 0 ? s : last);
}
