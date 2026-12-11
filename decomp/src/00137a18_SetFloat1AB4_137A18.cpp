// 0x137A18 SetFloat1AB4_137A18(obj, f12): the float at +0x1AB4 of the object = the float argument (f12).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x137A18, SetFloat1AB4_137A18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.stf(obj + 0x1AB4, farg(ctx, 0));
    retVoid(ctx);
}
