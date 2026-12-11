// 0x1195E8 SizeForKind1E4(obj): by obj+0x1E4 (signed): 0 or 1 gives 12, 2 gives 16, anything else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1195E8, SizeForKind1E4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int32_t k = static_cast<int32_t>(g.ld32(arg(ctx, 0) + 0x1E4));
    ret(ctx, k < 0 ? 0 : k < 2 ? 12 : k == 2 ? 16 : 0);
}
