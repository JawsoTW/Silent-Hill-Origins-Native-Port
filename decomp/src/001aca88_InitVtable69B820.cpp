// 0x1ACA88 InitVtable69B820(obj): *obj = 0x69B820 (a C++ object's table of methods); returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ACA88, InitVtable69B820, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0x69B820u);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
