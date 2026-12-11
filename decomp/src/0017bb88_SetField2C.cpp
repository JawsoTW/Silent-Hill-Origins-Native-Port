// 0x17BB88 SetField2C(obj, value): obj+0x2C = value; then value set: obj+0x30 = 1 and returns 1, value 0 (whole
// register): obj+0x28 = 0 (v0 left as it was).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17BB88, SetField2C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x2C, arg(ctx, 1));
    if (reg64(ctx, 5) == 0)
    {
        g.st32(obj + 0x28, 0);
        return retVoid(ctx);
    }
    g.st32(obj + 0x30, 1);
    ret(ctx, 1);
}
