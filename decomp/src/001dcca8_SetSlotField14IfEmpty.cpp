// 0x1DCCA8 SetSlotField14IfEmpty(obj, x): s = obj + (offset at 0x33E664); if the word at s+0x14 is 0, it becomes x.
// Returns the old word.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DCCA8, SetSlotField14IfEmpty, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t s = arg(ctx, 0) + g.ld32(0x33E664u);
    const uint32_t old = g.ld32(s + 0x14u);
    if (old == 0)
        g.st32(s + 0x14u, arg(ctx, 1));
    ret(ctx, old);
}
