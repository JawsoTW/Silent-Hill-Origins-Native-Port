// 0x1DCE30 ReturnSelf_1DCE30(obj): returns obj (a vtable stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DCE30, ReturnSelf_1DCE30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    ret(ctx, arg(ctx, 0));
}
