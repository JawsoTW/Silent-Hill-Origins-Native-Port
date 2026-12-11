// 0x1A4F50 Return0_1A4F50(): returns 0 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A4F50, Return0_1A4F50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
