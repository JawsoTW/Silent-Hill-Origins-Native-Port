// 0x106AD0 SetFloat4C0_106AD0(obj, f12): the float at +0x4C0 of the object = the float argument (f12).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x106AD0, SetFloat4C0_106AD0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.stf(obj + 0x4C0, farg(ctx, 0));
    retVoid(ctx);
}
