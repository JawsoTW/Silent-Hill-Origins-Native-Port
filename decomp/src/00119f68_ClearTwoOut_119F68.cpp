// 0x119F68 ClearTwoOut_119F68(obj, p): writes 0 to *obj and *p.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x119F68, ClearTwoOut_119F68, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1), p = arg(ctx, 2);
    g.st32(obj, 0);
    g.st32(p, 0);
    retVoid(ctx);
}
