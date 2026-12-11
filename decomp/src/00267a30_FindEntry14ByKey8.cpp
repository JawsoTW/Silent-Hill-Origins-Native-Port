// 0x267A30 FindEntry14ByKey8(array, key): array = {entries +0, count +4}; the first 0x14-byte entry whose +8 is key,
// or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x267A30, FindEntry14ByKey8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t array = arg(ctx, 0), key = arg(ctx, 1);
    const uint32_t count = g.ld32(array + 4);
    if (count == 0)
        return ret(ctx, 0);
    uint32_t e = g.ld32(array);
    for (uint32_t i = 1;; ++i, e += 0x14)
    {
        if (g.ld32(e + 8) == key)
            return ret(ctx, e);
        if (!(i < count))
            return ret(ctx, 0);
    }
}
