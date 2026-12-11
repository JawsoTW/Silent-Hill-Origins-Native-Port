// 0x1E08B8 Return12_1E08B8(): returns 12.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E08B8, Return12_1E08B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 12u);
}
