// 0x101D28 SetField1E0(obj, value): obj+0x1E0 = the third argument; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x101D28, SetField1E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 2);
    g.st32(obj + 0x1E0, value);
    ret(ctx, 1);
}
