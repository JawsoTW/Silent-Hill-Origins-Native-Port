// 0x13B088 Return0_13B088(): returns 0 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13B088, Return0_13B088, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
