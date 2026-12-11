// 0x102008 SetField1E4(obj, value): obj+0x1E4 = the third argument, obj+0x2A4 = 1; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x102008, SetField1E4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 2);
    g.st32(obj + 0x1E4, value);
    g.st32(obj + 0x2A4, 1);
    ret(ctx, 1);
}
