// 0x105820 AdvanceField10By12(obj): obj+0x14 = 0, obj+0x10 += 12; returns the new +0x10.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x105820, AdvanceField10By12, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(obj + 0x10);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x10, t1 + 0xC);
    ret(ctx, t1 + 0xC);
}
