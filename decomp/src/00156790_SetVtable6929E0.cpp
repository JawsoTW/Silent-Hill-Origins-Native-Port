// 0x156790 SetVtable6929E0(obj): obj+0 = 0x6929E0 (its vtable); returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x156790, SetVtable6929E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0x6929E0u);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
