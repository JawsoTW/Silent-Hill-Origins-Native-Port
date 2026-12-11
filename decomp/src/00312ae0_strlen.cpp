// 0x312AE0 strlen(s): the number of characters before the string's ending 0. newlib's.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x312AE0, strlen, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    uint32_t n = 0;
    while (g.ld8(s + n) != 0)
        ++n;
    ret(ctx, n);
}
