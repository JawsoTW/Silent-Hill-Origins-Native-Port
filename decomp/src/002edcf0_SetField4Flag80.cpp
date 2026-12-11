// 0x2EDCF0 SetField4Flag80(obj, value): obj+4 = value and flag 0x80 set in obj+0; returns the flags.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2EDCF0, SetField4Flag80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj);
    g.st32(obj + 4, value);
    g.st32(obj, t1 | 128u);
    ret(ctx, t1 | 128u);
}
