// 0x1BE2D0 NthNode_2DC(obj): node number (obj+0x320) of the list from (obj+0x2DC)->+4, linked by +4; 0 when the
// list is shorter (or the number is below 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BE2D0, NthNode_2DC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t node = g.ld32(g.ld32(obj + 0x2DCu) + 4u);
    const int64_t n = static_cast<int32_t>(g.ld32(obj + 0x320u));
    for (int64_t i = 0; node != 0; ++i)
    {
        if (i == n)
            break;
        node = g.ld32(node + 4u);
    }
    ret(ctx, node);
}
