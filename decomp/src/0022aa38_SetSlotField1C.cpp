// 0x22AA38 SetSlotField1C(value): +0x1C of the slot at 0x730FC8 + the offset at 0x6B3EA0 = value; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22AA38, SetSlotField1C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x730FC8u + g.ld32(0x6B3EA0u) + 0x1C, arg(ctx, 0));
    ret(ctx, 1);
}
