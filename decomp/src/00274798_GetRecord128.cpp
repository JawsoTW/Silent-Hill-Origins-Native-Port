// 0x274798 GetRecord128(table, index): the index-th 128-byte record of the table (array at +0x58) when index is
// below the count (+4, unsigned), else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x274798, GetRecord128, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0), index = arg(ctx, 1);
    if (index >= g.ld32(table + 4u))
        return ret(ctx, 0);
    const uint32_t records = g.ld32(table + 0x58u);
    setReg(ctx, 3, records);
    return ret(ctx, records + (index << 7));
}
