// 0x17E5D8 GetTable3388B8(value): the index-th word of the table at 0x3388B8.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17E5D8, GetTable3388B8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    ret(ctx, g.ld32(0x3388B8u + (value << 2)));
}
