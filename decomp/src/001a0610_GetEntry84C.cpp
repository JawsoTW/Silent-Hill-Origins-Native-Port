// 0x1A0610 GetEntry84C(obj, i): word i of the array at obj+0x84C; i = -1 means the current one (obj+0x80C).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A0610, GetEntry84C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t i = reg64(ctx, 5) == sext(0xFFFFFFFFu) ? g.ld32(obj + 0x80C) : arg(ctx, 1);
    ret(ctx, g.ld32(g.ld32(obj + 0x84C) + (i << 2)));
}
