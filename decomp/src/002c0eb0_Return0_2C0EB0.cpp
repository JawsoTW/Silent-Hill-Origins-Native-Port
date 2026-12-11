// 0x2C0EB0 Return0_2C0EB0(): returns 0 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2C0EB0, Return0_2C0EB0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0);
}
