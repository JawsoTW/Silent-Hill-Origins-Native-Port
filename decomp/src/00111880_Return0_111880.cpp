// 0x111880 Return0_111880(): returns 0 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x111880, Return0_111880, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
