// 0x19BBB8 MarkIfKey94(obj, p): with q = p->+4 set: when obj+0x94 is q->+0, obj+0x98 = obj+0x88 = 1; returns 1. q =
// 0: nothing (v0 left as it was).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19BBB8, MarkIfKey94, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t q = g.ld32(arg(ctx, 1) + 4);
    if (q == 0)
        return retVoid(ctx);
    const uint32_t key = g.ld32(q);
    if (g.ld32(obj + 0x94) == key)
    {
        g.st32(obj + 0x98, 1);
        g.st32(obj + 0x88, 1);
    }
    ret(ctx, 1);
}
