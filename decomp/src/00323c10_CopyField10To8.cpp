// 0x323C10 CopyField10To8 (src, dst): dst->+8 = src->+0x10; returns that value
#include "decomp_d.h"

PS2X_DECOMP(0x323C10, CopyField10To8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = g.ld32(arg(ctx, 0) + 0x10);
    g.st32(arg(ctx, 1) + 8, value);
    ret(ctx, value);
}
