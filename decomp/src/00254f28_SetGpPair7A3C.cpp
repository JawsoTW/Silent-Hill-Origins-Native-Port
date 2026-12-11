// 0x254F28 SetGpPair7A3C(a, b): stores a at gp-0x7A3C and b at gp-0x7A38. v0 is left as it came in.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x254F28, SetGpPair7A3C, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(reg(ctx, 28) - 0x7A3Cu, reg(ctx, 4));
    g.st32(reg(ctx, 28) - 0x7A38u, reg(ctx, 5));
    retVoid(ctx);
}
