// 0x316030 rand (): newlib's rand: the reent (0x686CCC) seed at +0x58 = seed * 1103515245 + 12345, returned & 0x7FFFFFFF
#include "decomp_d.h"

PS2X_DECOMP(0x316030, rand, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = g.ld32(0x686CCCu);
    const uint32_t s = g.ld32(r + 0x58) * 0x41C64E6Du + 0x3039u;
    g.st32(r + 0x58, s);
    ret(ctx, s & 0x7FFFFFFFu);
}
