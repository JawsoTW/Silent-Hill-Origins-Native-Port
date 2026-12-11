// 0x1657E0 SetField28_1657E0(obj, value): the word at +0x28 of the object = value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1657E0, SetField28_1657E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1), value = arg(ctx, 2);
    g.st32(obj + 0x28, value);
    retVoid(ctx);
}
