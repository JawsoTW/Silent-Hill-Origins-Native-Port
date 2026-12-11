// 0x11B8D8 HasField8C(obj): 1 if obj+0x8C is set, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11B8D8, HasField8C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x8C) != 0 ? 1u : 0u);
}
