// 0x109B60 MakeHeapPairs(first, last): std::make_heap of the 8-byte entries in [first, last), ordered by their first
// word (unsigned), as libstdc++ does it (__adjust_heap / __push_heap inlined). v0 is left as the original leaves it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x109B60, MakeHeapPairs, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t first = arg(ctx, 0);
    const int32_t len = static_cast<int32_t>(arg(ctx, 1) - first) >> 3;
    if (len < 2)
        return ret(ctx, 1);
    auto at = [&](int32_t i) { return first + static_cast<uint32_t>(i) * 8; };
    auto key = [&](int32_t i) { return g.ld32(at(i)); };
    uint32_t v0 = 0;
    for (int32_t parent = (len - 2) / 2;; --parent)
    {
        const uint64_t value = g.ld64(at(parent));
        const uint32_t vkey = static_cast<uint32_t>(value);
        // __adjust_heap: move the hole down to a leaf, always taking the larger child
        int32_t hole = parent, child = 2 * parent + 2;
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
        // __push_heap: back up while the parent is smaller than value
        for (int32_t up = (hole - 1) / 2; parent < hole && key(up) < vkey; up = (hole - 1) / 2)
        {
            g.st64(at(hole), g.ld64(at(up)));
            hole = up;
        }
        g.st64(at(hole), value);
        v0 = at(hole);
        if (parent == 0)
            break;
    }
    ret(ctx, v0);
}
