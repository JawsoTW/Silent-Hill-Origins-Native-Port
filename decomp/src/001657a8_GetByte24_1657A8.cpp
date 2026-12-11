// 0x1657A8 GetByte24_1657A8(obj): the byte at +0x24 of the object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1657A8, GetByte24_1657A8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    ret(ctx, g.ld8(obj + 0x24));
}
