// 0x101CF8 GetRecord60Word24(obj, i): the word at +0x24 of record i (0x60 bytes each) of the array at obj+0xD8, or 0
// for i = -1 (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x101CF8, GetRecord60Word24, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 5) == sext(0xFFFFFFFFu))
        return ret(ctx, 0);
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(arg(ctx, 1) * 0x60u + g.ld32(obj + 0xD8) + 0x24));
}
