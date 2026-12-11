// 0x274990 GetField38(object): the word at object + 0x38 (only reached through a pointer).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x274990, GetField38_274990, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x38u));
}
