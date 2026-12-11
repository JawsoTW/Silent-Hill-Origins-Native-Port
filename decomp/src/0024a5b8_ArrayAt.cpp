// 0x24A5B8 ArrayAt(array, i): the address of element i of array = {data +0, ..., element size +0xC}.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24A5B8, ArrayAt, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t array = arg(ctx, 0);
    ret(ctx, g.ld32(array) + g.ld32(array + 0xC) * arg(ctx, 1));
}
