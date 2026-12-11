// 0x1AB5C8 SetFloat20_1AB5C8(obj, f12): stores f12 at obj +0x20.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AB5C8, SetFloat20_1AB5C8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.stf(arg(ctx, 0) + 0x20u, ctx->f[12]);
    retVoid(ctx);
}
