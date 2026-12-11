// 0x109CE8 SortHeapPairs(first, last): std::sort_heap of the 8-byte entries in [first, last), ordered by their first
// word (unsigned): the heap MakeHeapPairs builds becomes sorted. Returns the last end it used (first + 8), or 1 for
// fewer than 2 entries.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x109CE8, SortHeapPairs, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t first = arg(ctx, 0);
    uint32_t last = arg(ctx, 1);
    if (static_cast<int32_t>(last - first) >> 3 < 2)
        return ret(ctx, 1);
    auto at = [&](int32_t i) { return first + static_cast<uint32_t>(i) * 8; };
    auto key = [&](int32_t i) { return g.ld32(at(i)); };
    do
    {
        // pop_heap: the largest goes to the end, the old last entry is pushed back in from the top
        const int32_t len = static_cast<int32_t>(last - first - 8) >> 3;
        const uint64_t value = g.ld64(last - 8);
        const uint32_t vkey = static_cast<uint32_t>(value);
        g.st64(last - 8, g.ld64(first));
        last -= 8;
        int32_t hole = 0, child = 2;
        while (child < len)
        {
            if (key(child) < key(child - 1))
                --child;
            g.st64(at(hole), g.ld64(at(child)));
            hole = child;
            child = 2 * (child + 1);
        }
        if (child == len)
        {
            g.st64(at(hole), g.ld64(at(child - 1)));
            hole = child - 1;
        }
        for (int32_t up = (hole - 1) / 2; hole > 0 && key(up) < vkey; up = (hole - 1) / 2)
        {
            g.st64(at(hole), g.ld64(at(up)));
            hole = up;
        }
        g.st64(at(hole), value);
    } while (!(static_cast<int32_t>(last - first) >> 3 < 2));
    ret(ctx, last);
}
