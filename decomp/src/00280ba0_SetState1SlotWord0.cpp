// 0x280BA0 SetState1SlotWord0(obj, value): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), sets the +0
// word of the first whose +0x20 is 1 to value. Returns obj. Quirk of the original: if neither is, value is written
// at address 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x280BA0, SetState1SlotWord0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t slots = g.ld32(obj + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t found = 0;
    for (uint32_t i = 0; i < 2; ++i)
        if (g.ld32(slots + (i << 6) + 0x20) == 1)
        {
            found = slots + (i << 6);
            break;
        }
    g.st32(found, value);
    ret(ctx, obj);
}
