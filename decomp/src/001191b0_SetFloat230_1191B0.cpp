// 0x1191B0 SetFloat230_1191B0(obj, f12): the float at +0x230 of the object = the float argument (f12).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1191B0, SetFloat230_1191B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.stf(obj + 0x230, farg(ctx, 0));
    retVoid(ctx);
}
