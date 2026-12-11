// 0x1DFA18 GetAtBase33E6D0(value): the word at off + the base held at 0x33E6D0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DFA18, GetAtBase33E6D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    ret(ctx, g.ld32(value + g.ld32(0x33E6D0u)));
}
