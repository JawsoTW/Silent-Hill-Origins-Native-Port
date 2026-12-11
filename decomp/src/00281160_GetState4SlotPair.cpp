// 0x281160 GetState4SlotPair(obj, out4, out8): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), the
// first whose +0x20 is 4 gives *out4 = its +4 and *out8 = its +8. Returns obj. Quirk of the original: if neither is,
// the words at addresses 4 and 8 are used.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x281160, GetState4SlotPair, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out4 = arg(ctx, 1), out8 = arg(ctx, 2);
    const uint32_t slots = g.ld32(obj + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t found = 0;
    for (uint32_t i = 0; i < 2; ++i)
        if (g.ld32(slots + (i << 6) + 0x20) == 4)
        {
            found = slots + (i << 6);
            break;
        }
    g.st32(out4, g.ld32(found + 4));
    g.st32(out8, g.ld32(found + 8));
    ret(ctx, obj);
}
