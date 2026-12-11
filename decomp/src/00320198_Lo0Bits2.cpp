// 0x320198 Lo0Bits2(y): the math library's own copy of lo0bits (see 0x29FCD8 Lo0Bits): the number of zero bits at
// the bottom of *y, which is shifted right by that much; 32 (and *y kept) if *y is 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x320198, Lo0Bits2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t y = arg(ctx, 0);
    uint32_t x = g.ld32(y);
    if (x & 7u)
    {
        if (x & 1u)
            return ret(ctx, 0);
        if (x & 2u)
        {
            g.st32(y, x >> 1);
            return ret(ctx, 1);
        }
        g.st32(y, x >> 2);
        return ret(ctx, 2);
    }
    uint32_t k = 0;
    if (!(x & 0xFFFFu))
    {
        k = 16;
        x >>= 16;
    }
    if (!(x & 0xFFu))
    {
        k += 8;
        x >>= 8;
    }
    if (!(x & 0xFu))
    {
        k += 4;
        x >>= 4;
    }
    if (!(x & 3u))
    {
        k += 2;
        x >>= 2;
    }
    if (!(x & 1u))
    {
        ++k;
        x >>= 1;
        if (x == 0)
            return ret(ctx, 32);
    }
    g.st32(y, x);
    ret(ctx, k);
}
