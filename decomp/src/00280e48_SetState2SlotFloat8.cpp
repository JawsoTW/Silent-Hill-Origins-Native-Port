// 0x280E48 SetState2SlotFloat8(obj, f12): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), sets the
// float at +8 of the first whose +0x20 is 2 to f12. Returns obj. Quirk of the original: if neither is, f12 is written
// at address 8.
#include "upper_fpu.h"

PS2X_DECOMP(0x280E48, SetState2SlotFloat8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t slots = g.ld32(obj + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t found = 0;
    for (uint32_t i = 0; i < 2; ++i)
        if (g.ld32(slots + (i << 6) + 0x20) == 2)
        {
            found = slots + (i << 6);
            break;
        }
    g.stf(found + 8, farg(ctx, 0));
    ret(ctx, obj);
}
