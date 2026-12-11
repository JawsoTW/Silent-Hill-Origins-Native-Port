// 0x1DA868 SetFlag4At2(p, on): sets (on not 0) or clears bit 2 of the byte at p+2. v0 is left as 0xFFFFFFFB (the
// mask) when clearing, as in the game.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DA868, SetFlag4At2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    const uint8_t b = g.ld8(p + 2u);
    if (reg64(ctx, 5) != 0)
    {
        g.st8(p + 2u, static_cast<uint8_t>(b | 4u));
        retVoid(ctx);
        return;
    }
    g.st8(p + 2u, static_cast<uint8_t>(b & ~4u));
    ret(ctx, 0xFFFFFFFBu);
}
