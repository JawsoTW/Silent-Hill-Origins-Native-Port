// 0x2625C8 GetSlot730FC8Plus20(obj): *out = the word at 0x730FC8, plus 0x20; returns it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2625C8, GetSlot730FC8Plus20, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(0x730FC8u) + 0x20;
    g.st32(obj, t1);
    ret(ctx, t1);
}
