// 0x1DFC80 Return4_1DFC80(): returns 4 (a vtable stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DFC80, Return4_1DFC80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    ret(ctx, 0x4u);
}
