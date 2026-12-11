// 0x1E3B50 GetBlockEntryData(value, value2): the address +8 of entry i of a block (block + the offset at
// block+8+i*4).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E3B50, GetBlockEntryData, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), value2 = arg(ctx, 1);
    ret(ctx, value + g.ld32(value + (value2 << 2) + 8) + 8);
}
