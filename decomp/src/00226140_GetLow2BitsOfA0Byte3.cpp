// 0x226140 GetLow2BitsOfA0Byte3(obj): the low 2 bits of byte +3 of what obj+0xA0 points to.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x226140, GetLow2BitsOfA0Byte3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld8(g.ld32(obj + 0xA0) + 3) & 3);
}
