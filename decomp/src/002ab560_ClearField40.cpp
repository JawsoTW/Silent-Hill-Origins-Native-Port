// 0x2AB560 ClearField40 (obj): obj->+0x40 = 0; returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2AB560, ClearField40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 0x40, 0);
    ret(ctx, 1);
}
