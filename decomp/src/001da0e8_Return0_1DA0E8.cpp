// 0x1DA0E8 Return0_1DA0E8(): returns 0 (a vtable stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DA0E8, Return0_1DA0E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    ret(ctx, 0x0u);
}
