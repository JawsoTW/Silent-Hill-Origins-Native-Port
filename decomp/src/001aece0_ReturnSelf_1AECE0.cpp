// 0x1AECE0 ReturnSelf_1AECE0(obj): returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AECE0, ReturnSelf_1AECE0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, arg(ctx, 0));
}
