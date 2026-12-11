// 0x2E3578 ReturnTicksPerSecond (): returns 0x11940000 (a fixed rate constant)
#include "decomp_d.h"

PS2X_DECOMP(0x2E3578, ReturnTicksPerSecond, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    ret(ctx, 0x11940000u);
}
