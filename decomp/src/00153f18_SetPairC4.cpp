// 0x153F18 SetPairC4(obj, value, value2): obj+0xC8 = b, obj+0xC4 = a.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x153F18, SetPairC4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1), value2 = arg(ctx, 2);
    g.st32(obj + 0xC8, value2);
    g.st32(obj + 0xC4, value);
    retVoid(ctx);
}
