// 0x1D8800 Global339DA0_1D8800(): the word at 0x339DA0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D8800, Global339DA0_1D8800, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x339DA0u));
}
