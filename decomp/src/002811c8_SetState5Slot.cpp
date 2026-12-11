// 0x2811C8 SetState5Slot(obj, a, b): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), the first whose
// +0x20 is 5 gets {+0 = a, +4 = b} (none: they go to address 0). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2811C8, SetState5Slot, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t slots = g.ld32(obj + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t hit = 0;
    for (uint32_t i = 0; i < 2; ++i)
        if (g.ld32(slots + i * 64 + 0x20) == 5)
        {
            hit = slots + i * 64;
            break;
        }
    g.st32(hit + 4, arg(ctx, 2));
    g.st32(hit, arg(ctx, 1));
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
