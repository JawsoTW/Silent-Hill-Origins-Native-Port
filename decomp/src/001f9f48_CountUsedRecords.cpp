// 0x1F9F48 CountUsedRecords(p): records {size, a, b, ...} one after another (next = p + size + 4) until a size of 0;
// counts those with both a and b non-zero.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F9F48, CountUsedRecords, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t p = arg(ctx, 0);
    uint32_t size = g.ld32(p);
    uint32_t n = 0;
    if (size == 0)
        return ret(ctx, 0);
    do
    {
        if (g.ld32(p + 4u) != 0 && g.ld32(p + 8u) != 0)
            ++n;
        p = p + size + 4u;
        size = g.ld32(p);
    } while (size != 0);
    ret(ctx, n);
}
