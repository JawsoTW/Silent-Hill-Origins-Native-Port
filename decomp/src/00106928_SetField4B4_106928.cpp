// 0x106928 SetField4B4_106928(obj, value): the word at +0x4B4 of the object = value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x106928, SetField4B4_106928, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0x4B4, value);
    retVoid(ctx);
}
