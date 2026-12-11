// 0x192130 ClearFieldB8_192130(obj): the word at +0xB8 of the object = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x192130, ClearFieldB8_192130, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0xB8, 0);
    retVoid(ctx);
}
