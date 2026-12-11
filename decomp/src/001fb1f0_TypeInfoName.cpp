// 0x1FB1F0 TypeInfoName(info): type_info::name(): the word at info+0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FB1F0, TypeInfoName, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, ld32(rdram, arg(ctx, 0)));
}
