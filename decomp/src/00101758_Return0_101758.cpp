// 0x101758 Return0_101758(): returns 0 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x101758, Return0_101758, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
