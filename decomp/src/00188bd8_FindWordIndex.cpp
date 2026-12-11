// 0x188BD8 FindWordIndex(arr, key): the index of key among the words at arr (count at arr->+0x100), or -1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x188BD8, FindWordIndex, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t arr = arg(ctx, 0), key = arg(ctx, 1);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(arr + 0x100)); ++i)
        if (g.ld32(arr + static_cast<uint32_t>(i) * 4) == key)
            return ret(ctx, static_cast<uint32_t>(i));
    ret(ctx, 0xFFFFFFFFu);
}
