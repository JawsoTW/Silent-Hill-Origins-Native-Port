// 0x2EDCD8 SetField14Flag40(obj, value): obj+0x14 = value and flag 0x40 set in obj+0; returns the flags.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2EDCD8, SetField14Flag40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj);
    g.st32(obj + 0x14, value);
    g.st32(obj, t1 | 64u);
    ret(ctx, t1 | 64u);
}
