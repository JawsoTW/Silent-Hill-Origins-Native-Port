// 0x25EE28 SetSlotField40(value): +0x40 of the slot (block 0x730FC8) at the offset held at 0x6B4190 = value, or that
// slot's +0x58 when value is 0; returns it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25EE28, SetSlotField40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t off = g.ld32(0x6B4190u);
    uint64_t value = reg64(ctx, 4);
    if (value == 0)
        value = sext(g.ld32(0x730FC8u + off + 0x58));
    g.st32(0x730FC8u + off + 0x40, static_cast<uint32_t>(value));
    setReg64(ctx, 2, value);
    retVoid(ctx);
}
