// 0x1F9BE0 MergeByKey(dst, src): merges the sorted pointer array src = {array +0, count +4} into the sorted array dst
// (same layout, room assumed), by the items' +8 key (ascending, signed difference), working from the back; dst's
// count becomes the sum (returned). An empty src leaves everything (v0 too) as it was.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F9BE0, MergeByKey, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t n2 = g.ld32(src + 4);
    if (n2 == 0)
        return retVoid(ctx);
    const uint32_t n1 = g.ld32(dst + 4), a = g.ld32(dst), b = g.ld32(src);
    auto after = [&](uint32_t item, uint32_t key) // item's key is after key
    { return static_cast<int32_t>(g.ld32(item + 8) - key) > 0; };
    uint32_t i = n1, j = n2;
    do
    {
        --j;
        const uint32_t item = g.ld32(b + j * 4);
        if (i != 0 && after(g.ld32(a + (i - 1) * 4), g.ld32(item + 8)))
        {
            const uint32_t key = g.ld32(item + 8);
            do
            {
                g.st32(a + (i + j) * 4, g.ld32(a + (i - 1) * 4));
                --i;
            } while (i != 0 && after(g.ld32(a + (i - 1) * 4), key));
        }
        g.st32(a + (i + j) * 4, item);
    } while (j != 0);
    g.st32(dst + 4, n1 + n2);
    ret(ctx, n1 + n2);
}
