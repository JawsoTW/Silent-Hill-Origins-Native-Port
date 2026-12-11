// 0x303470 CountDistinctIds(set): set = {count +4, groups +8 (0x28 bytes each, a pointer at +0 to {n +0x20,
// entries +0x24 (12 bytes each, id +0)})}: the number of different ids over all groups, ids 0 and 0xFFFFFFFF not
// counted. Done as the original: round after round, find the smallest id above the last one found.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x303470, CountDistinctIds, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t set = arg(ctx, 0);
    const uint32_t count = g.ld32(set + 4);
    uint32_t found = 0, last = 0;
    for (;;)
    {
        uint32_t best = 0xFFFFFFFFu;
        if (count != 0)
        {
            const uint32_t groups = g.ld32(set + 8);
            for (uint32_t i = 0; i < count; ++i)
            {
                const uint32_t grp = g.ld32(groups + i * 0x28u);
                const uint32_t n = g.ld32(grp + 0x20);
                if (n == 0)
                    continue;
                uint32_t e = g.ld32(grp + 0x24);
                for (uint32_t j = 0; j < n; ++j, e += 0xC)
                {
                    const uint32_t id = g.ld32(e);
                    if (last < id && id < best)
                        best = id;
                }
            }
        }
        if (best == 0xFFFFFFFFu)
            return ret(ctx, found);
        ++found;
        last = best;
    }
}
