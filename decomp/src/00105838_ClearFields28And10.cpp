// 0x105838 ClearFields28And10(obj): obj+0x28 = 0 and obj+0x10 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x105838, ClearFields28And10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x28, 0);
    g.st32(obj + 0x10, 0);
    retVoid(ctx);
}
