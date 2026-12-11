// 0x146850 ResetField114(obj): byte +2 of what obj+0x114 points to = 0, obj+0x100 = 0; returns that pointer.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x146850, ResetField114, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(obj + 0x114);
    g.st8(t1 + 2, 0);
    g.st32(obj + 0x100, 0);
    ret(ctx, t1);
}
