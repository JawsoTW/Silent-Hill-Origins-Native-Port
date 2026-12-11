// 0x1D9728 FindIn6F89E0(value): the index (0-31) of value in the 32-word table at 0x6F89E0, or -1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D9728, FindIn6F89E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t i = 0; i < 32; ++i)
        if (sext(g.ld32(0x6F89E0u + i * 4)) == reg64(ctx, 4))
            return ret(ctx, i);
    ret(ctx, 0xFFFFFFFFu);
}
