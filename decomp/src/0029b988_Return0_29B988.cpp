// 0x29B988 Return0(): returns 0: a streambuf virtual's default (C++ library).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B988, Return0_29B988, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, 0);
}
