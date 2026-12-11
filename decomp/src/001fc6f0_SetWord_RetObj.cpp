// 0x1FC6F0 SetWord_RetObj(obj, value): *obj = value; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FC6F0, SetWord_RetObj, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj, value);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
