// 0x24B0E8 SetSlotField4At6B3F60(value): the word +4 of the slot (block 0x730FC8) at the offset held at 0x6B3F60 =
// value; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24B0E8, SetSlotField4At6B3F60, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    const uint32_t t1 = 0x730FC8u + g.ld32(0x6B3F60u);
    g.st32(t1 + 4, value);
    ret(ctx, 1);
}
