// 0x1254A8 SetFlagF80(obj): obj+0xF80 = 1; returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1254A8, SetFlagF80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0xF80, 1);
    ret(ctx, 1);
}
