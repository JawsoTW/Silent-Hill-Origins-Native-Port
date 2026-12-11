// 0x2A9C70 SetHalf5A (obj, v): the 16-bit obj->+0x5A = v (v0 left as it was)
#include "decomp_d.h"

PS2X_DECOMP(0x2A9C70, SetHalf5A, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    g.st16(arg(ctx, 0) + 0x5A, static_cast<uint16_t>(arg(ctx, 1)));
    retVoid(ctx);
}
