// 0x10F1C8 SetIfEmpty(p, value): when value is not 0 and *p is 0: *p = value and returns 1; else returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10F1C8, SetIfEmpty, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    if (reg64(ctx, 5) == 0 || g.ld32(p) != 0)
        return ret(ctx, 0);
    g.st32(p, arg(ctx, 1));
    ret(ctx, 1);
}
