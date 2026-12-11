// 0x103430 GetRecord60Word58(obj, value): the word at +0x58 of record value (0x60 bytes each) of the array at
// obj+0xD8.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x103430, GetRecord60Word58, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    ret(ctx, g.ld32((value * 96u) + g.ld32(obj + 0xD8) + 0x58));
}
