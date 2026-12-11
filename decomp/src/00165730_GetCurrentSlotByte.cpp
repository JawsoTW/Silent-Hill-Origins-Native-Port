// 0x165730 GetCurrentSlotByte(obj): byte +4 of slot (byte +0x28) of the table at +0x24 of p.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x165730, GetCurrentSlotByte, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    ret(ctx, g.ld8(g.ld32(obj + 0x24) + (g.ld8(obj + 0x28) << 2) + 4));
}
