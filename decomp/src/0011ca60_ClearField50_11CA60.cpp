// 0x11CA60 ClearField50_11CA60(obj): the word at +0x50 of the object = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11CA60, ClearField50_11CA60, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x50, 0);
    retVoid(ctx);
}
