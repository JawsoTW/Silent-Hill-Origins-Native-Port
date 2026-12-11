// 0x17E458 ClearTable6BF9A0(): zeroes the 18 words at 0x6BF9A0 (last first).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17E458, ClearTable6BF9A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t at = 0x6BF9E4u;
    for (int i = 0; i < 18; ++i, at -= 4)
        g.st32(at, 0);
    ret(ctx, at);
}
