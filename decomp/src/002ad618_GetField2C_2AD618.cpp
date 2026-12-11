// 0x2AD618 GetField2C_2AD618(obj): the word at +0x2C of the object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2AD618, GetField2C_2AD618, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x2C));
}
