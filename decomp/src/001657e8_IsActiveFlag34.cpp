// 0x1657E8 IsActiveFlag34(_, p): 0 if p->+0 is 0; else 1 if p->+0x10 is 0; else bit 0 of the halfword p->+0x34.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1657E8, IsActiveFlag34, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 1);
    if (g.ld32(p) == 0)
        return ret(ctx, 0);
    if (g.ld32(p + 0x10) == 0)
        return ret(ctx, 1);
    ret(ctx, g.ld16(p + 0x34) & 1u);
}
