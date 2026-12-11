// 0x317700 StrLen16(s): the number of 16-bit characters before the ending 0 (a wide-string strlen).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x317700, StrLen16, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0);
    uint32_t n = 0;
    while (g.ld16(s + n * 2) != 0)
        ++n;
    ret(ctx, n);
}
