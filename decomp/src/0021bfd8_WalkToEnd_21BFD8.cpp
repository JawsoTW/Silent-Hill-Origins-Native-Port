// 0x21BFD8 WalkToEnd_21BFD8(obj): walks the list from obj+0xC (linked by +0) to its end; returns 0 (the walk ends
// on the null link, as in the game).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21BFD8, WalkToEnd_21BFD8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t node = g.ld32(arg(ctx, 0) + 0xCu); node != 0; node = g.ld32(node))
    {
    }
    ret(ctx, 0);
}
