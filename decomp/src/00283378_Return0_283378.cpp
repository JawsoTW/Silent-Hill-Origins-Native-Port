// 0x283378 Return0(): returns 0 (only reached through a pointer).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x283378, Return0_283378, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, 0);
}
