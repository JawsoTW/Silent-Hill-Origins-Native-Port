// 0x13C3C0 GetPart30(obj): the pointer at +0x40, plus 0x30. (Name from what it does; see GetPart40.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13C3C0, GetPart30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 0x40) + 0x30);
}
