// 0x2F7220 SetSlot7214C8Pair(i, a, b): entry i of the 36-byte table at 0x7214C8 gets +0x1C = a, +0x20 = b. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2F7220, SetSlot7214C8Pair, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t e = 0x7214C8u + arg(ctx, 0) * 0x24u;
    g.st32(e + 0x1C, arg(ctx, 1));
    g.st32(e + 0x20, arg(ctx, 2));
    ret(ctx, 1);
}
