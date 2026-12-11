// 0x165760 AnyByteSet24(_, p): 1 if any of the first (byte p+0x24) bytes at p+7, p+11, p+15 ... (every 4th) is set,
// else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x165760, AnyByteSet24, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 1);
    const uint8_t n = g.ld8(p + 0x24);
    for (uint8_t i = 0; i < n; ++i)
        if (g.ld8(p + 7 + i * 4u) != 0)
            return ret(ctx, 1);
    ret(ctx, 0);
}
