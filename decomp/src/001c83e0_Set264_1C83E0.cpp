// 0x1C83E0 Set264_1C83E0(obj, value): the word at obj+0x264 = value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C83E0, Set264_1C83E0, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 0) + 0x264u, arg(ctx, 1));
    retVoid(ctx);
}
