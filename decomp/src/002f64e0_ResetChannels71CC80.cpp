// 0x2F64E0 ResetChannels71CC80(): the two 0x2010-byte entries at 0x71CC80: +0 = -1, +0xC = 0; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2F64E0, ResetChannels71CC80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t e = 0x71CC80u; e < 0x71CC80u + 0x4020u; e += 0x2010)
    {
        g.st32(e, 0xFFFFFFFFu);
        g.st32(e + 0xC, 0);
    }
    ret(ctx, 1);
}
