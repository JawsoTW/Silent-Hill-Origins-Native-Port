// 0x1A0630 SetEntry84C(obj, value, i): word i of the array at obj+0x84C = value; i = -1 means the current one
// (obj+0x80C). Returns the address.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A0630, SetEntry84C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t i = reg64(ctx, 6) == sext(0xFFFFFFFFu) ? g.ld32(obj + 0x80C) : arg(ctx, 2);
    const uint32_t at = g.ld32(obj + 0x84C) + (i << 2);
    g.st32(at, arg(ctx, 1));
    ret(ctx, at);
}
