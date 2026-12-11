// 0x2558B8 UnlinkNode40(obj): takes node (+0x40 next, +0x44 the link pointing at it) out of its list, node+0x3C = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2558B8, UnlinkNode40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj + 0x40);
    const uint32_t t2 = g.ld32(obj + 0x44);
    g.st32(t2, t1);
    const uint32_t t3 = g.ld32(obj + 0x40);
    const uint32_t t4 = g.ld32(obj + 0x44);
    g.st32(t3 + 4, t4);
    g.st32(obj + 0x3C, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns a0 (argument 0, the whole register)
    retVoid(ctx);
}
