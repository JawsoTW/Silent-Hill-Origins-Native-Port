// 0x1E3B68 GetBlockEntryData_1E3B68(value, value2): the same as 0x1E3B50.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E3B68, GetBlockEntryData_1E3B68, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), value2 = arg(ctx, 1);
    ret(ctx, value + g.ld32(value + (value2 << 2) + 8) + 8);
}
