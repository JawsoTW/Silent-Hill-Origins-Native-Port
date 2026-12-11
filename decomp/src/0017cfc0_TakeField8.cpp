// 0x17CFC0 TakeField8(obj): returns obj+8 and clears it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17CFC0, TakeField8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t old = g.ld32(obj + 8);
    if (old != 0)
        g.st32(obj + 8, 0);
    ret(ctx, old);
}
