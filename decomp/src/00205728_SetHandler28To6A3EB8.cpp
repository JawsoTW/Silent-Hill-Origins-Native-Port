// 0x205728 SetHandler28To6A3EB8(obj): obj+0x28 = 0x6A3EB8 (a table of methods); returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x205728, SetHandler28To6A3EB8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x28, 0x6A3EB8u);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
