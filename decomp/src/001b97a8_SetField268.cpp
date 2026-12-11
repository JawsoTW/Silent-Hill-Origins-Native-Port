// 0x1B97A8 SetField268(obj, ...): the word +0x268 = value (a1)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B97A8, SetField268, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x268u, arg(ctx, 1));
    retVoid(ctx);
}
