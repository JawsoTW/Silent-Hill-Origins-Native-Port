// 0x126EA8 SetField1454(obj, value): obj+0x1454 = value and obj+0x1450 = 1 (set); returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x126EA8, SetField1454, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0x1454, value);
    g.st32(obj + 0x1450, 1);
    ret(ctx, 1);
}
