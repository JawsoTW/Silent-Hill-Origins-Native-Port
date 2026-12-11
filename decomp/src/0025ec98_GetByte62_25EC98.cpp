// 0x25EC98 GetByte62_25EC98(obj): the byte at +0x62 of the object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25EC98, GetByte62_25EC98, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld8(obj + 0x62));
}
