// 0x29C300 Return1(): returns 1 (a C++ library virtual).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C300, Return1_29C300, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, 1);
}
