// 0x281820 Return1_281820(): returns 1 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x281820, Return1_281820, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
