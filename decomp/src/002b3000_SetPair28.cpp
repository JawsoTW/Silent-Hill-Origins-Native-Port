// 0x2B3000 SetPair28 (obj, v): obj->+0x2C = obj->+0x28 = v; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2B3000, SetPair28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 1);
    g.st32(obj + 0x2C, v);
    g.st32(obj + 0x28, v);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
