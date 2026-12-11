// 0x280C90 GetState1SlotNegFloatC(obj): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), minus the float
// at +0xC of the first whose +0x20 is 1 (in f0; v0 = that slot). Quirk of the original: if neither is, minus the
// float at address 0xC (v0 = 0).
#include "upper_fpu.h"

PS2X_DECOMP(0x280C90, GetState1SlotNegFloatC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t slots = g.ld32(arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t found = 0;
    for (uint32_t i = 0; i < 2; ++i)
        if (g.ld32(slots + (i << 6) + 0x20) == 1)
        {
            found = slots + (i << 6);
            break;
        }
    ctx->f[0] = neg_s(g.ldf(found + 0xC));
    ret(ctx, found);
}
