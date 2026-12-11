// 0x1B97B8 SetFloat270(obj, ...): the float +0x270 = f12
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B97B8, SetFloat270, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.stf(obj + 0x270u, farg(ctx, 0));
    retVoid(ctx);
}
