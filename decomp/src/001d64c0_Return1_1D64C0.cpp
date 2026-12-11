// 0x1D64C0 Return1_1D64C0(): returns 1 (a vtable stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D64C0, Return1_1D64C0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    ret(ctx, 0x1u);
}
