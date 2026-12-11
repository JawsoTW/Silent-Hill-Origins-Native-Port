// 0x2506E0 FindIndex16(table, key): the index of the first 16-byte entry (array at table->+0x10, count at +4) whose
// +0 word is key, or -1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2506E0, FindIndex16, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0), key = arg(ctx, 1);
    const uint32_t entries = g.ld32(table + 0x10);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(table + 4)); ++i)
        if (g.ld32(entries + static_cast<uint32_t>(i) * 16) == key)
            return ret(ctx, static_cast<uint32_t>(i));
    ret(ctx, 0xFFFFFFFFu);
}
