// 0x1D2C70 InitVtable6A0DF0(obj): obj+0 = 0, +8 = 0x6A0DF0 (a table of methods), +4 = 0; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D2C70, InitVtable6A0DF0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0);
    g.st32(obj + 8, 0x6A0DF0u);
    g.st32(obj + 4, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
