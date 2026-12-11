// 0x190300 SetPartC0Field2C(obj, value): (obj->+0xC0)->+0x2C = value when +0xC0 is set; returns +0xC0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x190300, SetPartC0Field2C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 0xC0);
    if (p != 0)
        g.st32(p + 0x2C, arg(ctx, 1));
    ret(ctx, p);
}
