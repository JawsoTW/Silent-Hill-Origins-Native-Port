// 0x187410 GetPart24FieldC(obj): (obj->+0x24)->+0xC when obj+0x10 and +0x24 are set, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x187410, GetPart24FieldC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x10) == 0)
        return ret(ctx, 0);
    const uint32_t p = g.ld32(obj + 0x24);
    ret(ctx, p == 0 ? 0 : g.ld32(p + 0xC));
}
