// 0x178E40 IncFieldBC(obj): obj+0xBC += 1; returns the new value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x178E40, IncFieldBC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(obj + 0xBC) + 1;
    g.st32(obj + 0xBC, t1);
    ret(ctx, t1);
}
