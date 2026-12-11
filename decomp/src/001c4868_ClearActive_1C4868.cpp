// 0x1C4868 ClearActive_1C4868(obj): the word at obj+0x20 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C4868, ClearActive_1C4868, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 0) + 0x20u, 0);
    retVoid(ctx);
}
