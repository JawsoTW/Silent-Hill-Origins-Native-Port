// 0x2AD508 PopFromList28(obj): takes the last word off the array at obj+0x28 (count at +0x2C) and returns it; 0 when
// empty (see AppendToList28).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2AD508, PopFromList28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t n = g.ld32(obj + 0x2C);
    if (n == 0)
        return ret(ctx, 0);
    const uint32_t arr = g.ld32(obj + 0x28);
    g.st32(obj + 0x2C, n - 1);
    ret(ctx, g.ld32(arr + ((n - 1) << 2)));
}
