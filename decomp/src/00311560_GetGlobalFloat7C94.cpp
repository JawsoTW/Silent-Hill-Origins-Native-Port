// 0x311560 GetGlobalFloat7C94 (): f0 = the float at gp-0x7C94, v0 untouched
#include "decomp_d.h"

PS2X_DECOMP(0x311560, GetGlobalFloat7C94, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    ctx->f[0] = g.ldf(reg(ctx, 28) - 0x7C94);
    retVoid(ctx);
}
