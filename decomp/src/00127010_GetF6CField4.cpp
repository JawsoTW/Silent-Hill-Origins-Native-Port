// 0x127010 GetF6CField4(obj): obj->+0xF6C->+4, or 0 when +0xF6C is 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x127010, GetF6CField4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 0xF6C);
    ret(ctx, p == 0 ? 0 : g.ld32(p + 4));
}
