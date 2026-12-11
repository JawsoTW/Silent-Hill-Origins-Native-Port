// 0x1FAAD0 SwapHandler_5BF5DC(fn): stores fn in the word at 0x5BF5DC and returns the old one (a set_*_handler).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FAAD0, SwapHandler_5BF5DC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t old = ld32(rdram, 0x5BF5DCu);
    st32(rdram, 0x5BF5DCu, arg(ctx, 0));
    setReg(ctx, 3, 0x5C0000u);
    ret(ctx, old);
}
