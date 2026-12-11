// 0x23AAD0 GetWordGp7B68(): returns the word at gp-0x7B68.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x23AAD0, GetWordGp7B68, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(reg(ctx, 28) - 0x7B68u));
}
