// 0x249008 GetWordGp7AE4(): returns the word at gp-0x7AE4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x249008, GetWordGp7AE4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(reg(ctx, 28) - 0x7AE4u));
}
