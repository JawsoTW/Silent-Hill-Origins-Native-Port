// 0x282DB8 SetAtOffset67E6E4(value, value2): the word at p + the offset held at 0x67E6E4 = value; returns p.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x282DB8, SetAtOffset67E6E4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), value2 = arg(ctx, 1);
    const uint32_t t1 = g.ld32(0x67E6E4u);
    g.st32(value + t1, value2);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns value (the whole register)
    retVoid(ctx);
}
