// 0x125598 GetCurrentEntry98Float2C(value): entry value->+0xB2C (152 bytes each) of the array at (value->+0xB24)->+8:
// its float +0x2C (f0); returns the entry address.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125598, GetCurrentEntry98Float2C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    const uint32_t t1 = (g.ld32(value + 0xB2C) * 152u) + g.ld32(g.ld32(value + 0xB24) + 8);
    ctx->f[0] = g.ldf(t1 + 0x2C);
    ret(ctx, t1);
}
