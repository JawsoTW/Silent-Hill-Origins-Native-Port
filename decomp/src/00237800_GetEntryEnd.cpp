// 0x237800 GetEntryEnd(value): with e = p + the offset held at 0x6B416C: e+0x28 + e+0x2C + 0x58.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x237800, GetEntryEnd, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    const uint32_t t1 = value + g.ld32(0x6B416Cu);
    ret(ctx, g.ld32(t1 + 0x28) + g.ld32(t1 + 0x2C) + 0x58);
}
