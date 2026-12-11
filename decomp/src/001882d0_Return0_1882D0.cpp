// 0x1882D0 Return0_1882D0(): returns 0 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1882D0, Return0_1882D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
