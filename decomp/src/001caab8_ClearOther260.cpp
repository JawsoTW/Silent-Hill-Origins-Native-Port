// 0x1CAAB8 ClearOther260(self, other): the word at other+0x260 = 0 (self is not used).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CAAB8, ClearOther260, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 1) + 0x260u, 0);
    retVoid(ctx);
}
