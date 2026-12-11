// 0x101778 Return0_101778(): returns 0 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x101778, Return0_101778, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
