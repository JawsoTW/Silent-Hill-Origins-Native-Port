// 0x24A268 ClearField4_24A268(obj): the word at +4 of the object = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24A268, ClearField4_24A268, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 4, 0);
    retVoid(ctx);
}
