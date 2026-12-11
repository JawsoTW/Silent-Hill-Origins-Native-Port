// 0x1A8850 ClearField8_1A8850(obj): obj+8 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A8850, ClearField8_1A8850, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 8u, 0);
    retVoid(ctx);
}
