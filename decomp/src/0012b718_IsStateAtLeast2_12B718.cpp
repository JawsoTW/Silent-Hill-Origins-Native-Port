// 0x12B718 IsStateAtLeast2_12B718(obj): a method: 1 when the state +0x2850 is 2 or more (signed), else 0 (funcs2
// starts it 2 words early, a dead tail).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12B718, IsStateAtLeast2_12B718, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, static_cast<int32_t>(g.ld32(arg(ctx, 0) + 0x2850)) >= 2 ? 1u : 0u);
}
