// 0x1CC770 AllFive100(obj): 1 when the five words at obj+0x274 are all 100, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CC770, AllFive100, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t all = 1;
    for (uint32_t i = 0; i < 5; ++i)
        if (g.ld32(obj + 0x274 + i * 4) != 100)
            all = 0;
    ret(ctx, all);
}
