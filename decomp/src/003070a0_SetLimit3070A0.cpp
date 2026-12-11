// 0x3070A0 SetLimit3070A0 (obj, which, v): with obj and its +0x14 (p) set: which 1 and v nonzero: p->+0x10 = v, which 2:
// p->+0x14 = v, both return obj. Everything else returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x3070A0, SetLimit3070A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), v = arg(ctx, 2);
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t p = g.ld32(obj + 0x14);
    if (p == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint64_t which = reg64(ctx, 5);
    if (which == 1)
    {
        if (reg64(ctx, 6) == 0)
        {
            ret(ctx, 0);
            return;
        }
        g.st32(p + 0x10, v);
        setReg64(ctx, 2, reg64(ctx, 4));
        retVoid(ctx);
        return;
    }
    if (which == 2)
    {
        g.st32(p + 0x14, v);
        setReg64(ctx, 2, reg64(ctx, 4));
        retVoid(ctx);
        return;
    }
    ret(ctx, 0);
}
