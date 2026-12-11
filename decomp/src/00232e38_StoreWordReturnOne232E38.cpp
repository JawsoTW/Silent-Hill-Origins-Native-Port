// 0x232E38 StoreWordReturnOne232E38(p, value): *p = value; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x232E38, StoreWordReturnOne232E38, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0), arg(ctx, 1));
    return ret(ctx, 1);
}
