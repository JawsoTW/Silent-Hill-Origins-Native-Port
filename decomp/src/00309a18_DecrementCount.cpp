// 0x309A18 DecrementCount (count): *count -= 1; returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x309A18, DecrementCount, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t count = arg(ctx, 0);
    g.st32(count, g.ld32(count) - 1);
    ret(ctx, 1);
}
