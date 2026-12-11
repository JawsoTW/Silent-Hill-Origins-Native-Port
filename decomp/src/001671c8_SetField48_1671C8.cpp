// 0x1671C8 SetField48_1671C8(obj, value): the word at +0x48 of the object = value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1671C8, SetField48_1671C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0x48, value);
    retVoid(ctx);
}
