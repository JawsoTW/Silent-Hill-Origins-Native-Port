// 0x2DBFA0 InitList(obj): an empty list: +0 = 0, +4 and +8 = the address of +4; returns that address.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2DBFA0, InitList, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0);
    g.st32(obj + 8, obj + 4);
    g.st32(obj + 4, obj + 4);
    ret(ctx, obj + 4);
}
