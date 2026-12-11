// 0x324878 FindById (id, obj): looks through the groups from obj->+0x28 (next at +0x14), each with a list of items from
// +8 (next at +0x38), for the item whose first word is id; returns it, or 0
#include "decomp_d.h"

PS2X_DECOMP(0x324878, FindById, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t id = reg64(ctx, 4);
    for (uint32_t group = g.ld32(arg(ctx, 1) + 0x28); group != 0; group = g.ld32(group + 0x14))
        for (uint32_t item = g.ld32(group + 8); item != 0; item = g.ld32(item + 0x38))
            if (sext(g.ld32(item)) == id)
            {
                ret(ctx, item);
                return;
            }
    ret(ctx, 0);
}
