// 0x126E90 GetPairF70(obj, p, q): *a = obj+0xF70, *b = obj+0xF74; returns the first.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x126E90, GetPairF70, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1), q = arg(ctx, 2);
    const uint32_t t1 = g.ld32(obj + 0xF70);
    g.st32(p, t1);
    const uint32_t t2 = g.ld32(obj + 0xF74);
    g.st32(q, t2);
    ret(ctx, t1);
}
