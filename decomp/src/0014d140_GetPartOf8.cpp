// 0x14D140 GetPartOf8(obj): the pointer at +4 of what obj's +8 points to, plus 0x10; 0 when +8 is 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14D140, GetPartOf8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(arg(ctx, 0) + 8);
    ret(ctx, p ? g.ld32(p + 4) + 0x10 : 0u);
}
