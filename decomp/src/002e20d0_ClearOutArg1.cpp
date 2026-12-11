// 0x2E20D0 ClearOutArg1 (obj, &out): *out = 0; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2E20D0, ClearOutArg1, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 1), 0);
    ret(ctx, arg(ctx, 0));
}
