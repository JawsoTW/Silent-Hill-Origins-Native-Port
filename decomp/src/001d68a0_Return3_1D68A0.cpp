// 0x1D68A0 Return3_1D68A0(): returns 3 (a vtable stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D68A0, Return3_1D68A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    ret(ctx, 0x3u);
}
