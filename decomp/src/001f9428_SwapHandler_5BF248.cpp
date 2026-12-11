// 0x1F9428 SwapHandler_5BF248(fn): stores fn in the word at 0x5BF248 and returns the old one (a set_*_handler).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F9428, SwapHandler_5BF248, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t old = ld32(rdram, 0x5BF248u);
    st32(rdram, 0x5BF248u, arg(ctx, 0));
    setReg(ctx, 3, 0x5C0000u);
    ret(ctx, old);
}
