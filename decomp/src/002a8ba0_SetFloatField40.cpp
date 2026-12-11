// 0x2A8BA0 SetFloatField40 (obj, x f12): obj->+0x40 = x; v0 untouched
#include "decomp_d.h"

PS2X_DECOMP(0x2A8BA0, SetFloatField40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    g.stf(arg(ctx, 0) + 0x40, farg(ctx, 0));
    retVoid(ctx);
}
