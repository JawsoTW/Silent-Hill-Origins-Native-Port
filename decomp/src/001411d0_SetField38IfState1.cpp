// 0x1411D0 SetField38IfState1(obj, value): obj+0x38 = value when obj+0 is 1, else 0; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1411D0, SetField38IfState1, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x38, g.ld32(obj) == 1 ? arg(ctx, 1) : 0);
    ret(ctx, 1);
}
