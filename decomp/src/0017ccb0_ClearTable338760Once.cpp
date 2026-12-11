// 0x17CCB0 ClearTable338760Once(obj): unless obj+8 is set (then returns 0x340000): word +0x14 of each of the ten
// 24-byte entries at 0x338758 is cleared when its +4 is 0 or 1; then obj+8 = 1, returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17CCB0, ClearTable338760Once, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 8) != 0)
        return ret(ctx, 0x340000u);
    for (uint32_t at = 0x33876Cu, i = 0; i < 10; ++i, at += 0x18)
    {
        const uint32_t k = g.ld32(at - 0x10);
        if (k == 0 || k == 1)
            g.st32(at, 0);
    }
    g.st32(obj + 8, 1);
    ret(ctx, 1);
}
