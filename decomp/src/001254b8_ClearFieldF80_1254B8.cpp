// 0x1254B8 ClearFieldF80_1254B8(obj): the word at +0xF80 of the object = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1254B8, ClearFieldF80_1254B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0xF80, 0);
    retVoid(ctx);
}
