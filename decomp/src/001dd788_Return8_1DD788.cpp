// 0x1DD788 Return8_1DD788(): returns 8 (a vtable stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DD788, Return8_1DD788, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    ret(ctx, 0x8u);
}
