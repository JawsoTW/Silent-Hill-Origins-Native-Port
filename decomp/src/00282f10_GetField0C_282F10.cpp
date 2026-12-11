// 0x282F10 GetField0C(object): the word at object + 0x0C.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x282F10, GetField0C_282F10, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 0x0Cu));
}
