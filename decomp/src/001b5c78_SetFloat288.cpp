// 0x1B5C78 SetFloat288(obj, f12): the float +0x288 = f12
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B5C78, SetFloat288, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.stf(arg(ctx, 0) + 0x288u, farg(ctx, 0));
    retVoid(ctx);
}
