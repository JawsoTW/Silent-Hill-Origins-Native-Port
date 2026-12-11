// 0x1262A0 NotInListEA8(obj, value): 0 if value (whole register compared) is one of the obj+0xEA8 words at obj+0xE88,
// else 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1262A0, NotInListEA8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t n = g.ld32(obj + 0xEA8);
    if (n == 0)
        return ret(ctx, 1);
    for (uint64_t i = 0;;)
    {
        const uint32_t w = g.ld32(obj + 0xE88 + static_cast<uint32_t>(i) * 4);
        ++i;
        if (sext(w) == reg64(ctx, 5))
            return ret(ctx, 0);
        if (!(i < sext(n))) // the count compared unsigned as a 64-bit register
            return ret(ctx, 1);
    }
}
