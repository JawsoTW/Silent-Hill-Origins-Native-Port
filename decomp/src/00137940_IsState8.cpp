// 0x137940 IsState8(obj): 1 when obj+0x1B84 is 8, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x137940, IsState8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj + 0x1B84) == 8 ? 1u : 0u);
}
