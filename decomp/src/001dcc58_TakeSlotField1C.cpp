// 0x1DCC58 TakeSlotField1C(obj): 0 for a null obj (whole register); else s = obj + (word at 0x33E664), returns
// s+0x1C and clears it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DCC58, TakeSlotField1C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 4) == 0)
        return ret(ctx, 0);
    const uint32_t s = arg(ctx, 0) + g.ld32(0x33E664u);
    const uint32_t v = g.ld32(s + 0x1Cu);
    g.st32(s + 0x1Cu, 0);
    ret(ctx, v);
}
