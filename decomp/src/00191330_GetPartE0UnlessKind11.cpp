// 0x191330 GetPartE0UnlessKind11(obj): obj->+0xE0 when obj+0xE4 is set and +0xE0 is set with +0x54 not 0x11, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x191330, GetPartE0UnlessKind11, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0xE4) == 0)
        return ret(ctx, 0);
    const uint32_t p = g.ld32(obj + 0xE0);
    ret(ctx, p != 0 && g.ld32(p + 0x54) != 0x11u ? p : 0);
}
