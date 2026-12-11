// 0x1B6E28 SetFloatsC10(obj, f12, f13): obj+0xC = the second float argument (f13), obj+0x10 = the first (f12).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B6E28, SetFloatsC10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.stf(obj + 0xC, farg(ctx, 1));
    g.stf(obj + 0x10, farg(ctx, 0));
    retVoid(ctx);
}
