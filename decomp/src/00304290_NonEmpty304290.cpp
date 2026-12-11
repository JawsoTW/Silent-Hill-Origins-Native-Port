// 0x304290 NonEmpty304290 (p): p when p and its first word are both nonzero, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x304290, NonEmpty304290, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 4) == 0 || g.ld32(arg(ctx, 0)) == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
