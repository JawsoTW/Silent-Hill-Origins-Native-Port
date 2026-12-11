// 0x125650 Return0_125650(): returns 0 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125650, Return0_125650, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
