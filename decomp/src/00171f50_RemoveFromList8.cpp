// 0x171F50 RemoveFromList8(obj, value): removes the first word equal to value (whole register compared; not 0) from
// the list of obj+0x28 words at obj+8: the last word is moved into its place, value goes to the last place and the
// count goes down by one. Returns that last address, 0 if not found (v0 left as it was for an empty list or value 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x171F50, RemoveFromList8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), arr = obj + 8;
    if (g.ld32(obj + 0x28) == 0 || reg64(ctx, 5) == 0)
        return retVoid(ctx);
    for (uint64_t i = 0;;)
    {
        const uint32_t at = arr + static_cast<uint32_t>(i) * 4;
        if (sext(g.ld32(at)) == reg64(ctx, 5))
        {
            g.st32(at, g.ld32(arr + ((g.ld32(obj + 0x28) - 1) << 2)));
            const uint32_t last = arr + ((g.ld32(obj + 0x28) - 1) << 2);
            g.st32(last, arg(ctx, 1));
            g.st32(obj + 0x28, g.ld32(obj + 0x28) - 1);
            return ret(ctx, last);
        }
        ++i;
        if (!(i < sext(g.ld32(obj + 0x28)))) // the count is re-read each time, compared as a 64-bit register
            return ret(ctx, 0);
    }
}
