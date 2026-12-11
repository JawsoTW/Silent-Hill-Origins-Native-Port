// 0x22B050 SetSlotField10(value): the word +0x10 of the slot (block 0x730FC8) at the offset held at 0x6B3EA0 = value;
// returns value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22B050, SetSlotField10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    const uint32_t t1 = 0x730FC8u + g.ld32(0x6B3EA0u);
    g.st32(t1 + 0x10, value);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns value (the whole register)
    retVoid(ctx);
}
