// 0x2DBFD0 LinkNode20(obj, p): puts node (p, links at +0x20/+0x24) at the front of the list at obj+4 and adds one to
// the count obj+0; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2DBFD0, LinkNode20, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    g.st32(p + 0x24, 0);
    g.st32(p + 0x20, 0);
    const uint32_t t1 = g.ld32(obj + 4);
    g.st32(p + 0x24, obj + 4);
    g.st32(p + 0x20, t1);
    const uint32_t t2 = g.ld32(obj + 4);
    g.st32(t2 + 4, p + 0x20);
    g.st32(obj + 4, p + 0x20);
    const uint32_t t3 = g.ld32(obj) + 1;
    g.st32(obj, t3);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
