// 0x24A530 GetField4(obj): the word at +4. (Name from what it does.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24A530, GetField4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0) + 4));
}
