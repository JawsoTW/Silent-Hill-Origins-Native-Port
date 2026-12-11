// 0x304EA0 FindEntry24(array, key): array = {count +0, ..., entries +0xC}: the first 0x24-byte entry whose +0 is key,
// or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x304EA0, FindEntry24, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t array = arg(ctx, 0), key = arg(ctx, 1);
    const uint32_t count = g.ld32(array);
    if (count == 0)
        return ret(ctx, 0);
    uint32_t e = g.ld32(array + 0xC);
    for (uint32_t i = 1;; ++i, e += 0x24)
    {
        if (g.ld32(e) == key)
            return ret(ctx, e);
        if (!(i < count))
            return ret(ctx, 0);
    }
}
