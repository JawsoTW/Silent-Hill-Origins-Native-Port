// 0x2F9AE0 ClearSix2F9AE0 (obj): for the six pointers at obj->+0x40 + 0x1C8 0x1D8 0x1E8 0x1CC 0x1DC 0x1EC, the non-null ones get
// +0x28 = 0; returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2F9AE0, ClearSix2F9AE0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t t = g.ld32(arg(ctx, 0) + 0x40);
    for (uint32_t o : {0x1C8u, 0x1D8u, 0x1E8u, 0x1CCu, 0x1DCu, 0x1ECu})
    {
        const uint32_t p = g.ld32(t + o);
        if (p != 0)
            g.st32(p + 0x28, 0);
    }
    ret(ctx, 1);
}
