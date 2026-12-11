// 0x30D060 Init3Words30D060 (obj, a, b): obj->+0 = a, +8 = b, +4 = 0; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x30D060, Init3Words30D060, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, arg(ctx, 1));
    g.st32(obj + 8, arg(ctx, 2));
    g.st32(obj + 4, 0);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
