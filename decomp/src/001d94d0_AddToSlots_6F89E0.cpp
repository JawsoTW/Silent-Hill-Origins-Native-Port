// 0x1D94D0 AddToSlots_6F89E0(p): puts p in the first free (0) of the 32 slots at 0x6F89E0; returns 0 (0x700000
// when p is 0, as in the game).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D94D0, AddToSlots_6F89E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0x700000u);
        return;
    }
    for (uint32_t i = 0; i < 32; ++i)
        if (g.ld32(0x6F89E0u + i * 4u) == 0)
        {
            g.st32(0x6F89E0u + i * 4u, p);
            break;
        }
    ret(ctx, 0);
}
