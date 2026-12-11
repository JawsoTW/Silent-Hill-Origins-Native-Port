// 0x2F9C30 SetFourFields(obj, value, value2): obj+0xC, +0 and +8 = a, obj+4 = b.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2F9C30, SetFourFields, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1), value2 = arg(ctx, 2);
    g.st32(obj + 0xC, value);
    g.st32(obj + 4, value2);
    g.st32(obj, value);
    g.st32(obj + 8, value);
    retVoid(ctx);
}
