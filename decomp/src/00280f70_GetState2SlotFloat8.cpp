// 0x280F70 GetState2SlotFloat8(obj): of the two 64-byte slots at *(obj + the offset at gp-0x77E8), the float at +8
// of the first whose +0x20 is 2 (in f0; v0 = that slot). Quirk of the original: if neither is, the float at address 8
// (v0 = 0).
#include "upper_fpu.h"

PS2X_DECOMP(0x280F70, GetState2SlotFloat8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t slots = g.ld32(arg(ctx, 0) + g.ld32(reg(ctx, 28) - 0x77E8u));
    uint32_t found = 0;
    for (uint32_t i = 0; i < 2; ++i)
        if (g.ld32(slots + (i << 6) + 0x20) == 2)
        {
            found = slots + (i << 6);
            break;
        }
    ctx->f[0] = g.ldf(found + 8);
    ret(ctx, found);
}
