// 0x10FCF8 IsPart54Flag2Clear(obj): 0 if obj->+0x54 is set and its +0x4C has bit 1 set, else 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10FCF8, IsPart54Flag2Clear, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 0x54);
    ret(ctx, p != 0 && (g.ld32(p + 0x4C) & 2) != 0 ? 0 : 1);
}
