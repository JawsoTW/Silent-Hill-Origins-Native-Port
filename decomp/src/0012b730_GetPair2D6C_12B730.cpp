// 0x12B730 GetPair2D6C_12B730(obj, first, second): a method: *first = +0x2D6C, *second = +0x2D70 (funcs2 starts it 2
// words early, a dead tail). Leaves them in f0 and f1 as the game does.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12B730, GetPair2D6C_12B730, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ctx->f[0] = g.ldf(obj + 0x2D6C);
    g.stf(arg(ctx, 1), ctx->f[0]);
    ctx->f[1] = g.ldf(obj + 0x2D70);
    g.stf(arg(ctx, 2), ctx->f[1]);
    retVoid(ctx);
}
