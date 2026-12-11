// 0x2B7D08 SetFieldC018(value, value2): p+0xC018 = value; returns p.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2B7D08, SetFieldC018, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), value2 = arg(ctx, 1);
    g.st32(value + 0xC018, value2);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns value (the whole register)
    retVoid(ctx);
}
