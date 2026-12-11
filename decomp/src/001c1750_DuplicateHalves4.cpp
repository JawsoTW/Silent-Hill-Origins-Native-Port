// 0x1C1750 DuplicateHalves4(?, p): for 4 16-byte blocks from p (any alignment): bytes 8..15 = bytes 0..7. v0 is
// left as -1 (the loop counter), as in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C1750, DuplicateHalves4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t p = arg(ctx, 1);
    for (int block = 0; block < 4; ++block, p += 16u)
        for (uint32_t i = 0; i < 8; ++i)
            g.st8(p + 8u + i, g.ld8(p + i));
    ret(ctx, 0xFFFFFFFFu);
}
