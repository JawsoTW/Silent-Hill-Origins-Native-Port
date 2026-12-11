// 0x29B850 ReturnEof(): returns -1 (EOF): a streambuf virtual's default (C++ library).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B850, ReturnEof_29B850, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, static_cast<uint32_t>(-1));
}
