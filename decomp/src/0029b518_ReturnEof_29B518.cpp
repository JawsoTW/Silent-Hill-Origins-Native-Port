// 0x29B518 ReturnEof(): returns -1 (EOF): a streambuf virtual's default (C++ library).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B518, ReturnEof_29B518, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    return ret(ctx, static_cast<uint32_t>(-1));
}
