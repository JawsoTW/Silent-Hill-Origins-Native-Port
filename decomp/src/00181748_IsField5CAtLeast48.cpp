// 0x181748 IsField5CAtLeast48(obj): 1 when obj+0x5C >= obj+0x48 (signed), else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x181748, IsField5CAtLeast48, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, static_cast<int32_t>(g.ld32(obj + 0x5C)) >= static_cast<int32_t>(g.ld32(obj + 0x48)) ? 1u : 0u);
}
