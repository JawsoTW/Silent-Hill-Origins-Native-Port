// 0x1DA100 ReturnD00_1DA100(): returns 0xD00 (a vtable stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DA100, ReturnD00_1DA100, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    ret(ctx, 0xD00u);
}
