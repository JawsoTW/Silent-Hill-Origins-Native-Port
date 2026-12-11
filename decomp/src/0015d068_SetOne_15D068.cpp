// 0x15D068 SetOne_15D068(p): *p = 1.0f
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15D068, SetOne_15D068, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ctx->f[0] = 1.0f;
    g.st32(arg(ctx, 0), 0x3F800000u); // 1.0f
    retVoid(ctx);
}
