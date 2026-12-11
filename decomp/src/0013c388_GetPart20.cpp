// 0x13C388 GetPart20(obj): the pointer at +0x40, plus 0x20 (see GetPart40).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13C388, GetPart20, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 0x40) + 0x20);
}
