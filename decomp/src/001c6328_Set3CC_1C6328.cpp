// 0x1C6328 Set3CC_1C6328(obj, value): the word at obj+0x3CC = value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C6328, Set3CC_1C6328, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 0) + 0x3CCu, arg(ctx, 1));
    retVoid(ctx);
}
