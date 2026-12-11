// 0x1A8C00 SetField0_1A8C00(obj, value): the word at +0 of the object = value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A8C00, SetField0_1A8C00, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj, value);
    retVoid(ctx);
}
