// 0x312278 memchr(p, c, n): the address of the first byte c in the n bytes at p, or 0. newlib's.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x312278, memchr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0), n = arg(ctx, 2);
    const uint8_t c = static_cast<uint8_t>(arg(ctx, 1));
    for (uint32_t i = 0; i < n; ++i)
        if (g.ld8(p + i) == c)
            return ret(ctx, p + i);
    ret(ctx, 0);
}
