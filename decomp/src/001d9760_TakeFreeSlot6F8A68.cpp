// 0x1D9760 TakeFreeSlot6F8A68(): the table at 0x6F8A68 has 64 pairs {value, used}: marks the first unused one used
// and returns its value; 0 if all are used.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D9760, TakeFreeSlot6F8A68, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    for (uint32_t k = 0, e = 0x6F8A68u; k < 0x40; ++k, e += 8)
        if (g.ld32(e + 4u) == 0)
        {
            g.st32(e + 4u, 1);
            return ret(ctx, g.ld32(e));
        }
    ret(ctx, 0);
}
