// 0x29B608 Return0(): returns 0: a streambuf virtual's default (C++ library).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B608, Return0_29B608, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, 0);
}
