// 0x101770 Return0_101770(): returns 0 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x101770, Return0_101770, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
