// 0x1A8BE0 CopyHeadToNext_1A8BE0(p): p+4 = p+0; returns that word.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A8BE0, CopyHeadToNext_1A8BE0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    const uint32_t w = g.ld32(p);
    g.st32(p + 4u, w);
    ret(ctx, w);
}
