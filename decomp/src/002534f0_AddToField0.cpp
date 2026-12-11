// 0x2534F0 AddToField0(p, n): *p += n; returns the old value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2534F0, AddToField0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0), old = g.ld32(p);
    g.st32(p, old + arg(ctx, 1));
    ret(ctx, old);
}
