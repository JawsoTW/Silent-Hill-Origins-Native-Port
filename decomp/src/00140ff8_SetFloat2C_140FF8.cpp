// 0x140FF8 SetFloat2C_140FF8(obj, f12): the float at +0x2C of the object = the float argument (f12).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x140FF8, SetFloat2C_140FF8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.stf(obj + 0x2C, farg(ctx, 0));
    retVoid(ctx);
}
