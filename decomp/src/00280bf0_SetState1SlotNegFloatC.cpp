// 0x280BF0 SetState1SlotNegFloatC(obj, f12): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), sets the
// float at +0xC of the first whose +0x20 is 1 to -f12 (also left in f0). Returns obj. Quirk of the original: if
// neither is, it is written at address 0xC.
#include "upper_fpu.h"

PS2X_DECOMP(0x280BF0, SetState1SlotNegFloatC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t slots = g.ld32(obj + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t found = 0;
    for (uint32_t i = 0; i < 2; ++i)
        if (g.ld32(slots + (i << 6) + 0x20) == 1)
        {
            found = slots + (i << 6);
            break;
        }
    const float v = neg_s(farg(ctx, 0));
    ctx->f[0] = v;
    g.stf(found + 0xC, v);
    ret(ctx, obj);
}
