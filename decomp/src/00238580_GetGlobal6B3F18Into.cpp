// 0x238580 GetGlobal6B3F18Into(obj): *out = the word at 0x6B3F18; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x238580, GetGlobal6B3F18Into, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(0x6B3F18u);
    g.st32(obj, t1);
    ret(ctx, 1);
}
