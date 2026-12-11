// 0x165748 GetSlotByte(value, value2): byte +4 of the 4-byte slot (b & 0xFF) of the table at p.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x165748, GetSlotByte, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 1), value2 = arg(ctx, 2);
    ret(ctx, g.ld8(value + ((value2 & 255u) << 2) + 4));
}
