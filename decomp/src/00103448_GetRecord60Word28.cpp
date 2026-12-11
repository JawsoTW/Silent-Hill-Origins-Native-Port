// 0x103448 GetRecord60Word28(obj, j, i): word j at +0x28 of record i (0x60 bytes each) of the array at obj+0xD8; i =
// -1 (whole register) means the current one (obj+0x1A0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x103448, GetRecord60Word28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t i = reg64(ctx, 6) == sext(0xFFFFFFFFu) ? g.ld32(obj + 0x1A0) : arg(ctx, 2);
    ret(ctx, g.ld32(i * 0x60u + g.ld32(obj + 0xD8) + (arg(ctx, 1) << 2) + 0x28));
}
