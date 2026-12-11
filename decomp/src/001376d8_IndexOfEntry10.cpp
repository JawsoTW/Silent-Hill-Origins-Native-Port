// 0x1376D8 IndexOfEntry10(obj, key): obj = {.., count +4, .., entries +0x10}: the index of the first 16-byte entry
// whose +0 is key (whole register compared), or -1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1376D8, IndexOfEntry10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t n = g.ld32(obj + 4);
    if (n == 0)
        return ret(ctx, 0xFFFFFFFFu);
    uint32_t e = g.ld32(obj + 0x10);
    for (uint64_t i = 0;; e += 0x10)
    {
        if (sext(g.ld32(e)) == reg64(ctx, 5))
        {
            setReg64(ctx, 2, i);
            return retVoid(ctx);
        }
        ++i;
        if (!(i < sext(n))) // the count compared unsigned as a 64-bit register
            return ret(ctx, 0xFFFFFFFFu);
    }
}
