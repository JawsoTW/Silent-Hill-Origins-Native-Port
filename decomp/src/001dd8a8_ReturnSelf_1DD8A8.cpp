// 0x1DD8A8 ReturnSelf_1DD8A8(obj): returns obj (a vtable stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DD8A8, ReturnSelf_1DD8A8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    ret(ctx, arg(ctx, 0));
}
