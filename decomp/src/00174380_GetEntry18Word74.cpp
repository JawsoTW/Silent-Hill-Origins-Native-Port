// 0x174380 GetEntry18Word74(value, value2): the word at +0x74 of entry value2 (24 bytes each) of value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x174380, GetEntry18Word74, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), value2 = arg(ctx, 1);
    ret(ctx, g.ld32((value2 * 24u) + value + 0x74));
}
