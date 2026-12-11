// 0x255708 SetHandler28(obj, fn): obj+0x28 = fn, or the default 0x2548E0 when fn is 0; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x255708, SetHandler28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x28, reg64(ctx, 5) != 0 ? arg(ctx, 1) : 0x2548E0u);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
