// 0x171CD0 InitVtable695830(obj, value): obj+0 = value, obj+4 = 0x695830 (a table of methods); returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x171CD0, InitVtable695830, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj, value);
    g.st32(obj + 4, 0x695830u);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
