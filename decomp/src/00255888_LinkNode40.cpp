// 0x255888 LinkNode40(obj, p): puts node (p, links at +0x40/+0x44) at the front of obj's list at +8, node+0x3C = obj;
// returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x255888, LinkNode40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj + 8);
    g.st32(p + 0x44, obj + 8);
    g.st32(p + 0x40, t1);
    const uint32_t t2 = g.ld32(obj + 8);
    g.st32(t2 + 4, p + 0x40);
    g.st32(obj + 8, p + 0x40);
    g.st32(p + 0x3C, obj);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
