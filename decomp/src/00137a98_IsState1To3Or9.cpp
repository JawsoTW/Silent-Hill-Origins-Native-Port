// 0x137A98 IsState1To3Or9(obj): 1 when obj+0x14C0 is 1, 2, 3 or 9, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x137A98, IsState1To3Or9, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t state = g.ld32(arg(ctx, 0) + 0x14C0);
    ret(ctx, state - 1 < 3 || state == 9 ? 1 : 0);
}
