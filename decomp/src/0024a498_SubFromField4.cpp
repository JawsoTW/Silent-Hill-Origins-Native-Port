// 0x24A498 SubFromField4(obj, n): +4 -= n; returns the new value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24A498, SubFromField4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = g.ld32(obj + 4) - arg(ctx, 1);
    g.st32(obj + 4, v);
    ret(ctx, v);
}
