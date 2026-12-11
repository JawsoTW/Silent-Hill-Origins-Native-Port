// 0x178960 GetField8Then4(obj): obj->+8->+4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x178960, GetField8Then4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(g.ld32(obj + 8) + 4));
}
