// 0x281838 Return1_281838(): returns 1 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x281838, Return1_281838, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
