// 0x1ABFE0 GetFloat107C_1ABFE0(obj): returns the float at obj +0x107C in f0. (funcs2 starts it 2 words early, a dead tail.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ABFE0, GetFloat107C_1ABFE0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ctx->f[0] = g.ldf(arg(ctx, 0) + 0x107Cu);
    retVoid(ctx);
}
