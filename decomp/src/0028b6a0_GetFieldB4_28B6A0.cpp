// 0x28B6A0 GetFieldB4(object): the word at object + 0xB4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x28B6A0, GetFieldB4_28B6A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0xB4u));
}
