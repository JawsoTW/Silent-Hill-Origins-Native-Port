// 0x303C60 CountReferences (tab): for tab's entries (count +4, 0x28 bytes each at +8): first every used entry (+0 set) has its
// counter pair (+0x1C -> {+0, +4}) cleared; then for every used entry, each of its +4 references (indices in the
// array at +8, -1 = none) adds 1 to the referenced entry's counter. Returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x303C60, CountReferences, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t tab = arg(ctx, 0);
    uint32_t entry = g.ld32(tab + 8);
    for (uint32_t i = 0; i < g.ld32(tab + 4); ++i, entry += 0x28)
    {
        if (g.ld32(entry) == 0)
            continue;
        g.st32(g.ld32(entry + 0x1C) + 4, 0);
        g.st32(g.ld32(entry + 0x1C), 0);
    }
    if (g.ld32(tab + 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    entry = g.ld32(tab + 8);
    for (uint32_t i = 0; i < g.ld32(tab + 4); ++i, entry += 0x28)
    {
        if (g.ld32(entry) == 0)
            continue;
        uint32_t refs = g.ld32(entry + 8);
        for (uint32_t n = g.ld32(entry + 4); n != 0; --n, refs += 4)
        {
            const uint32_t index = g.ld32(refs);
            if (index == 0xFFFFFFFFu)
                continue;
            const uint32_t counter = g.ld32(index * 0x28u + g.ld32(tab + 8) + 0x1C);
            g.st32(counter, g.ld32(counter) + 1);
        }
    }
    ret(ctx, 0);
}
