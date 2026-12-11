// 0x165870 GetField24_165870(obj): the word at +0x24 of the object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x165870, GetField24_165870, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    ret(ctx, g.ld32(obj + 0x24));
}
