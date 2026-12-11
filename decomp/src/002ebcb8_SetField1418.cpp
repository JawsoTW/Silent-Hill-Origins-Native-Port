// 0x2EBCB8 SetField1418 (obj, unused, value): obj->+0x1418 = value; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2EBCB8, SetField1418, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 0x1418, arg(ctx, 2));
    ret(ctx, arg(ctx, 0));
}
