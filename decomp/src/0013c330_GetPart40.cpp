// 0x13C330 GetPart40(obj): the pointer at +0x40, plus 0x40 (a part inside what it points to). 222 call sites.
// (Name from what it does.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13C330, GetPart40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 0x40) + 0x40);
}
