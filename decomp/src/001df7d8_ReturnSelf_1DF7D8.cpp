// 0x1DF7D8 ReturnSelf_1DF7D8(obj): returns obj (a vtable stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DF7D8, ReturnSelf_1DF7D8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    ret(ctx, arg(ctx, 0));
}
