// 0x1AF530 SetColor_1AF530(obj, rgba): when rgba is set, copies its 4 bytes to obj +0x250..+0x253.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AF530, SetColor_1AF530, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t rgba = arg(ctx, 1);
    if (rgba == 0u)
        return retVoid(ctx);
    for (uint32_t i = 0; i < 4u; ++i)
        g.st8(obj + 0x250u + i, g.ld8(rgba + i));
    setReg(ctx, 2, g.ld8(rgba + 2u));
    setReg(ctx, 3, g.ld8(rgba + 3u));
    retVoid(ctx);
}
