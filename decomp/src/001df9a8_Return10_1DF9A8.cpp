// 0x1DF9A8 Return10_1DF9A8(): returns 0x10 (a vtable stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DF9A8, Return10_1DF9A8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    ret(ctx, 0x10u);
}
