// 0x12B6E0 GetField2BC4_12B6E0(obj): the word at +0x2BC4 of the object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12B6E0, GetField2BC4_12B6E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x2BC4));
}
