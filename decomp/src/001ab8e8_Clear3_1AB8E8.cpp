// 0x1AB8E8 Clear3_1AB8E8(obj): clears the words at obj +0, +4 and +8 and returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AB8E8, Clear3_1AB8E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0u);
    g.st32(obj + 4u, 0u);
    g.st32(obj + 8u, 0u);
    ret(ctx, obj);
}
