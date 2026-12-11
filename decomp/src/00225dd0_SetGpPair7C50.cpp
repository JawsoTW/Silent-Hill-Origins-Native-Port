// 0x225DD0 SetGpPair7C50(a, b): stores a at gp-0x7C50 and b at gp-0x7C4C. v0 is left as it came in.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x225DD0, SetGpPair7C50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(reg(ctx, 28) - 0x7C50u, reg(ctx, 4));
    g.st32(reg(ctx, 28) - 0x7C4Cu, reg(ctx, 5));
    retVoid(ctx);
}
