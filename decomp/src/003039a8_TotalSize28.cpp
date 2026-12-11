// 0x3039A8 TotalSize28(table): table->+4 * (0x28 + 4 * the word at table->+8 +4): the size of that many 0x28-byte
// records, each with that many words (added up one record at a time, as the original).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x3039A8, TotalSize28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0);
    const uint32_t count = g.ld32(table + 4);
    uint32_t size = count * 0x28u;
    for (uint32_t i = 0; i < count; ++i)
        size += g.ld32(g.ld32(table + 8) + 4) << 2;
    ret(ctx, size);
}
