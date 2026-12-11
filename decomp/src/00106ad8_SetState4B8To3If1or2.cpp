// 0x106AD8 SetState4B8To3If1or2(obj): obj+0x4B8 = 3 when it is 1 or 2; returns 3.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x106AD8, SetState4B8To3If1or2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x4B8) - 1u < 2u)
        g.st32(obj + 0x4B8, 3);
    ret(ctx, 3);
}
