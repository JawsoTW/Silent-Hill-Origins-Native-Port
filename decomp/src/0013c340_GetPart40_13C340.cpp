// 0x13C340 GetPart40_13C340(obj): the pointer at obj+0x40, plus 0x40 (like GetPart10 / GetPart20).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13C340, GetPart40_13C340, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x40) + 0x40);
}
