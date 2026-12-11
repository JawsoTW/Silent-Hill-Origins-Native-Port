// 0x307258 Kind307258 (obj, out): *out = 2 when bit 4 of obj->+0 is set, else 1; returns 2
#include "decomp_d.h"

PS2X_DECOMP(0x307258, Kind307258, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1);
    g.st32(out, 1);
    if ((g.ld32(obj) & 4u) != 0)
        g.st32(out, 2);
    ret(ctx, 2);
}
