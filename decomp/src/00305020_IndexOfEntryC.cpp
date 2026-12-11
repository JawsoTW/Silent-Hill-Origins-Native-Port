// 0x305020 IndexOfEntryC(array, key): array = {count +0, entries +4}: the index of the first 12-byte entry whose +0
// is key, or -1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x305020, IndexOfEntryC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t array = arg(ctx, 0), key = arg(ctx, 1);
    const uint32_t count = g.ld32(array);
    if (count == 0)
        return ret(ctx, 0xFFFFFFFFu);
    uint32_t e = g.ld32(array + 4);
    for (uint32_t i = 0;; e += 0xC)
    {
        if (g.ld32(e) == key)
            return ret(ctx, i);
        if (!(++i < count))
            return ret(ctx, 0xFFFFFFFFu);
    }
}
