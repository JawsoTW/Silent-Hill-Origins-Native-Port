// 0x2EDC80 InitTimer(obj, value): obj+8 = value, the float +0x10 = 1.0, flags +0: set 4 and clear 8, +4 = 1, +0x14 =
// 0, +0xC = 0; returns the flags.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2EDC80, InitTimer, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    const uint32_t t1 = (g.ld32(obj) | 4) & 0xFFFFFFF7u;
    g.st32(obj + 8, value);
    g.stf(obj + 0x10, 1.0f);
    g.st32(obj, t1);
    g.st32(obj + 4, 1);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0xC, 0);
    ctx->f[0] = 1.0f;
    ret(ctx, t1);
}
