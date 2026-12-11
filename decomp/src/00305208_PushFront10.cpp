// 0x305208 PushFront10(obj, p): pushes node onto the list *head (node+0x10 = old head, *head = node); returns the old
// head.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x305208, PushFront10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const uint32_t t1 = g.ld32(obj);
    g.st32(p + 0x10, t1);
    g.st32(obj, p);
    ret(ctx, t1);
}
