// 0x1E3B80 OffsetTableEntry8(block, i): like OffsetTableEntry, the word 8 bytes further on (block + offset[i] + 8).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E3B80, OffsetTableEntry8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t block = arg(ctx, 0), i = arg(ctx, 1);
    const uint32_t offset = g.ld32(block + 8 + i * 4);
    ret(ctx, g.ld32(block + offset + 8));
}
