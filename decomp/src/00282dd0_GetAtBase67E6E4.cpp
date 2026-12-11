// 0x282DD0 GetAtBase67E6E4(value): the word at p + the offset held at 0x67E6E4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x282DD0, GetAtBase67E6E4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    ret(ctx, g.ld32(value + g.ld32(0x67E6E4u)));
}
