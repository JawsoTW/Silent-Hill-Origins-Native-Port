// 0x1C7C30 StartTimer2A4(obj, value, value2): obj+0x2AC = c, +0x2A4 = 1, +0x2A8 = b, +0x2B0 = 0, +0x2B8 = 0; returns
// 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C7C30, StartTimer2A4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1), value2 = arg(ctx, 2);
    g.st32(obj + 0x2AC, value2);
    g.st32(obj + 0x2A4, 1);
    g.st32(obj + 0x2A8, value);
    g.st32(obj + 0x2B0, 0);
    g.st32(obj + 0x2B8, 0);
    ret(ctx, 1);
}
