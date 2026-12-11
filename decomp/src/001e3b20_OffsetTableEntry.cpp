// 0x1E3B20 OffsetTableEntry(block, i): a block with a table of offsets at +8: the word at block + offset[i].
// (Name is a guess.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E3B20, OffsetTableEntry, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t block = arg(ctx, 0), i = arg(ctx, 1);
    const uint32_t offset = g.ld32(block + 8 + i * 4);
    ret(ctx, g.ld32(block + offset));
}
