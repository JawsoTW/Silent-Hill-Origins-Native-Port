// 0x1E0438 GetAtBase33E6D4(value): the word at off + the base held at 0x33E6D4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E0438, GetAtBase33E6D4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    ret(ctx, g.ld32(value + g.ld32(0x33E6D4u)));
}
