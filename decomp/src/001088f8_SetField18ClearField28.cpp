// 0x1088F8 SetField18ClearField28(obj, value): obj+0x18 = value, obj+0x28 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1088F8, SetField18ClearField28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0x18, value);
    g.st32(obj + 0x28, 0);
    retVoid(ctx);
}
