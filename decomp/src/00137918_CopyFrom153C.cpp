// 0x137918 CopyFrom153C(obj): with p = obj->+0x153C set: obj+0x1B54 = p, obj+0x1B30 = p->+0x2D24, returns obj+0x1B2C;
// else returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x137918, CopyFrom153C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t p = g.ld32(obj + 0x153C);
    if (p == 0)
        return ret(ctx, 0);
    const uint32_t v = g.ld32(p + 0x2D24);
    g.st32(obj + 0x1B54, p);
    g.st32(obj + 0x1B30, v);
    ret(ctx, obj + 0x1B2C);
}
