// 0x1F4358 PickBuffer(obj, id): obj+0xC when id is set, obj+0x24 is set and id is obj+0x14; else obj+8.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F4358, PickBuffer, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t off = 8;
    if (reg64(ctx, 5) != 0 && g.ld32(obj + 0x24) != 0 && reg64(ctx, 5) == sext(g.ld32(obj + 0x14)))
        off = 0xC;
    ret(ctx, obj + off);
}
