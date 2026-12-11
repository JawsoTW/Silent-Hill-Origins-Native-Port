// 0x1CED80 SetSlotIfState5(obj, value, i): when word i at obj+0x26C is 5 it becomes value and returns 1; else returns
// 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CED80, SetSlotIfState5, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t at = arg(ctx, 0) + 0x26C + (arg(ctx, 2) << 2);
    if (g.ld32(at) != 5)
        return ret(ctx, 0);
    g.st32(at, arg(ctx, 1));
    ret(ctx, 1);
}
