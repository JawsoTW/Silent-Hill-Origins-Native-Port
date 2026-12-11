// 0x111B08 SetField44Float48(obj, value, f12): obj+0x44 = value, the float obj+0x48 = f12.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x111B08, SetField44Float48, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.stf(obj + 0x48, farg(ctx, 0));
    g.st32(obj + 0x44, value);
    retVoid(ctx);
}
