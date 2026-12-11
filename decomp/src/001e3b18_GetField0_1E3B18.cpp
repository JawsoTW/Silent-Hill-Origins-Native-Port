// 0x1E3B18 GetField0_1E3B18(obj): the word at +0 of the object.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E3B18, GetField0_1E3B18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj));
}
