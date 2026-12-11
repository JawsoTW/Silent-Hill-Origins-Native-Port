// 0x10A208 SortPairsByKey(first, last): std::__insertion_sort of the 8-byte entries in [first, last) by their first
// word (unsigned). v0 is left as the original leaves it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10A208, SortPairsByKey, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t first = arg(ctx, 0), last = arg(ctx, 1);
    if (first == last || first + 8 == last)
        return retVoid(ctx);
    uint32_t v0 = 0;
    for (uint32_t i = first + 8; i != last; i += 8)
    {
        const uint64_t val = g.ld64(i);
        const uint32_t key = static_cast<uint32_t>(val);
        if (key < g.ld32(first))
        {
            // move [first, i) up by one entry, then val goes first
            for (uint32_t from = i; from != first;)
            {
                from -= 8;
                g.st64(from + 8, g.ld64(from));
            }
            g.st64(first, val);
            v0 = 0;
        }
        else
        {
            uint32_t at = i;
            v0 = 0;
            while (key < g.ld32(at - 8))
            {
                g.st64(at, g.ld64(at - 8));
                at -= 8;
                v0 = g.ld32(at - 8);
            }
            g.st64(at, val);
        }
    }
    setReg(ctx, 2, v0);
    retVoid(ctx);
}
