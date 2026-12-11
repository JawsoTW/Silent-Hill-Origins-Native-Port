// 0x2B2AF8 SetFloat (p, f12): *p = f12; returns p
#include "decomp_d.h"

PS2X_DECOMP(0x2B2AF8, SetFloat, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    g.stf(p, farg(ctx, 0));
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
