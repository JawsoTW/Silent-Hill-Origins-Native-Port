// 0x126838 GetTable338338(value): the index-th word of the table at 0x338338 (index = the third argument).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x126838, GetTable338338, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 2);
    ret(ctx, g.ld32(0x338338u + (value << 2)));
}
