// 0x1B2AB8 SetField23C(obj, value): obj+0x23C = value, obj+0x238 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B2AB8, SetField23C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0x23C, value);
    g.st32(obj + 0x238, 0);
    retVoid(ctx);
}
