// 0x2870E0 FourForModes1To3(mode): 4 for modes 1, 2 and 3, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2870E0, FourForModes1To3, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint64_t mode = reg64(ctx, 4);
    return ret(ctx, (mode == 1 || mode == 2 || mode == 3) ? 4u : 0u);
}
