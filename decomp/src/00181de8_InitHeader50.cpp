// 0x181DE8 InitHeader50(obj, a, b, c): obj = {0, (c << 24) | (b << 16) | a, 0x50, 0}; returns 0x50.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x181DE8, InitHeader50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t w = (arg(ctx, 3) << 24) | (arg(ctx, 2) << 16) | arg(ctx, 1);
    g.st32(obj + 8, 0x50);
    g.st32(obj + 4, w);
    g.st32(obj + 0xC, 0);
    g.st32(obj, 0);
    ret(ctx, 0x50);
}
