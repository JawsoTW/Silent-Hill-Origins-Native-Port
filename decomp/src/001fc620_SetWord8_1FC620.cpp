// 0x1FC620 SetWord8_1FC620(obj, v): obj+8 = v.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FC620, SetWord8_1FC620, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 8u, arg(ctx, 1));
    retVoid(ctx);
}
