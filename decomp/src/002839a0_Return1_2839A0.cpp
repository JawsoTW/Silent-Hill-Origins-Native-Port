// 0x2839A0 Return1_2839A0(): returns 1 (a stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2839A0, Return1_2839A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1);
}
