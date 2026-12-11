// 0x1025D8 SetField210_1025D8(obj, value): the word at +0x210 of the object = value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1025D8, SetField210_1025D8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0x210, value);
    retVoid(ctx);
}
