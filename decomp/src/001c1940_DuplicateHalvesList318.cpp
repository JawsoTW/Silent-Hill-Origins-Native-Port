// 0x1C1940 DuplicateHalvesList318(obj): for each node of the list at obj+0x318 (+0 block, +4 next): in the 4
// 16-byte blocks from block, bytes 8..15 = bytes 0..7 (as 0x1C1750). Returns the last block + 0x40 (v0 unchanged
// when the list is empty), as in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C1940, DuplicateHalvesList318, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t node = g.ld32(arg(ctx, 0) + 0x318u);
    if (node == 0)
    {
        retVoid(ctx);
        return;
    }
    uint32_t p = 0;
    for (; node != 0; node = g.ld32(node + 4u))
    {
        p = g.ld32(node);
        for (int block = 0; block < 4; ++block, p += 16u)
            for (uint32_t i = 0; i < 8; ++i)
                g.st8(p + 8u + i, g.ld8(p + i));
    }
    ret(ctx, p);
}
