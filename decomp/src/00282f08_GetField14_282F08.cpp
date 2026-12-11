// 0x282F08 GetField14_282F08(obj): the word at +0x14 of the object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x282F08, GetField14_282F08, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x14));
}
