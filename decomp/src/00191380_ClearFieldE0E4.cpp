// 0x191380 ClearFieldE0E4(obj): obj+0xE4 = 0, obj+0xE0 = 0 (the other half of SetFieldE0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x191380, ClearFieldE0E4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0xE4, 0);
    g.st32(obj + 0xE0, 0);
    retVoid(ctx);
}
