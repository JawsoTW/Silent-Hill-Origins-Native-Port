// 0x1E9D90 GatherValues_1E9D90(obj, table): m = obj+0x24 (nothing without it, v0 unchanged); entry = word
// (obj+8) of the list at (obj+4)+8; for i < m+0x6C (count): word 1 of the i-th 0x50-byte record at m+0x70 =
// table[the first word of pair i (8 bytes each) at (entry+0x28)+0x1C]. Returns the last table address read (m+0x70
// when the count is not above 0), as in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E9D90, GatherValues_1E9D90, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), table = arg(ctx, 1);
    const uint32_t m = g.ld32(obj + 0x24u);
    if (m == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t entry = g.ld32((g.ld32(obj + 8u) << 2) + g.ld32(g.ld32(obj + 4u) + 8u));
    const int32_t count = static_cast<int32_t>(g.ld32(m + 0x6Cu));
    const uint32_t records = g.ld32(m + 0x70u);
    if (count <= 0)
    {
        ret(ctx, records);
        return;
    }
    uint32_t at = 0;
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t pairs = g.ld32(g.ld32(entry + 0x28u) + 0x1Cu);
        at = (g.ld32(pairs + static_cast<uint32_t>(i) * 8u) << 2) + table;
        g.st32(records + 4u + static_cast<uint32_t>(i) * 0x50u, g.ld32(at));
    }
    ret(ctx, at);
}
