// 0x1F9F90 CollectSpans(node, list, lo, hi): walks a packed list of records (record size at +0, a 0 size ends it;
// the next record starts 4 bytes after this one's size), adding every record with +4 and +8 set to list (array
// list->+0, count +4) and widening [*lo, *hi) to cover {start +8, length +0xC}.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F9F90, CollectSpans, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 1), lop = arg(ctx, 2), hip = arg(ctx, 3);
    uint32_t node = arg(ctx, 0);
    const bool any = g.ld32(node) != 0;
    uint32_t lo = g.ld32(lop), hi = g.ld32(hip), v0 = 0;
    if (any)
        do
        {
            if (g.ld32(node + 4) != 0 && g.ld32(node + 8) != 0)
            {
                const uint32_t count = g.ld32(list + 4), array = g.ld32(list);
                g.st32(array + count * 4, node);
                g.st32(list + 4, count + 1);
                const uint32_t start = g.ld32(node + 8), end = start + g.ld32(node + 0xC);
                if (start < lo)
                    lo = start;
                if (hi < end)
                    hi = end;
            }
            v0 = node + g.ld32(node);
            node = v0 + 4;
        } while (g.ld32(node) != 0);
    g.st32(lop, lo);
    g.st32(hip, hi);
    ret(ctx, v0); // what the original leaves in v0
}
