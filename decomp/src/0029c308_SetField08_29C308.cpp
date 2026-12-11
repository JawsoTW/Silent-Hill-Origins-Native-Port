// 0x29C308 SetField08(object, value) (C++ library): object->+0x08 = value; returns nothing.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C308, SetField08_29C308, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 0x08u, arg(ctx, 1));
    return retVoid(ctx);
}
