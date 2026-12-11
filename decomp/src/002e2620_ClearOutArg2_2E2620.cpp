// 0x2E2620 ClearOutArg2_2E2620 (obj, unused, &out): *out = 0; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2E2620, ClearOutArg2_2E2620, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 2), 0);
    ret(ctx, arg(ctx, 0));
}
