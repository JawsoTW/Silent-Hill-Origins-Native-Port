// 0x2DF6C8 Clear12(p): zeroes 3 words (+8, +4, +0); returns p.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2DF6C8, Clear12, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    g.st32(p + 8, 0);
    g.st32(p + 4, 0);
    g.st32(p + 0, 0);
    ret(ctx, p);
}
