// 0x1590C8 GetField4_1590C8(obj): the word at +4 of the object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1590C8, GetField4_1590C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 4));
}
