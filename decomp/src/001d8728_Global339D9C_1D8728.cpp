// 0x1D8728 Global339D9C_1D8728(): the word at 0x339D9C.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D8728, Global339D9C_1D8728, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x339D9Cu));
}
