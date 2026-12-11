// 0x2DBFB8 InitList_2DBFB8(obj): the same as 0x2DBFA0: +0 = 0, +4 and +8 = the address of +4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2DBFB8, InitList_2DBFB8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0);
    g.st32(obj + 8, obj + 4);
    g.st32(obj + 4, obj + 4);
    ret(ctx, obj + 4);
}
