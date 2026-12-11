// 0x13C350 GetPart10(obj): the pointer at +0x40, plus 0x10 (see GetPart40).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13C350, GetPart10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 0x40) + 0x10);
}
