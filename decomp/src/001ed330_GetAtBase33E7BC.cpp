// 0x1ED330 GetAtBase33E7BC(value): the word at off + the base held at 0x33E7BC.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ED330, GetAtBase33E7BC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    ret(ctx, g.ld32(value + g.ld32(0x33E7BCu)));
}
