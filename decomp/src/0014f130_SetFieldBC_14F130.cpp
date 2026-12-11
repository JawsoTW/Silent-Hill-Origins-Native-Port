// 0x14F130 SetFieldBC_14F130(obj, value): the word at +0xBC of the object = value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14F130, SetFieldBC_14F130, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0xBC, value);
    retVoid(ctx);
}
