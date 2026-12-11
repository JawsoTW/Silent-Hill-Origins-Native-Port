// 0x1ABFC8 Index16_1ABFC8(base, i): base + i * 16.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ABFC8, Index16_1ABFC8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, arg(ctx, 0) + (arg(ctx, 1) << 4));
}
