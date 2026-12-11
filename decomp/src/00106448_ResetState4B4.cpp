// 0x106448 ResetState4B4(obj, value): obj+0x4C4 = value, the float +0x4C0 = 1.0, +0x4BC = -1, +0, +0x4B4, +0x4B8 = 0;
// returns -1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x106448, ResetState4B4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 0x4C4, value);
    g.stf(obj + 0x4C0, 1.0f);
    g.st32(obj + 0x4BC, 0xFFFFFFFFu);
    g.st32(obj, 0);
    g.st32(obj + 0x4B4, 0);
    g.st32(obj + 0x4B8, 0);
    ctx->f[0] = 1.0f;
    ret(ctx, 0xFFFFFFFFu);
}
