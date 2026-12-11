// 0x231768 NonEmptyFlag231768(p): 4 if p is not NULL and the word at p is not 0, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x231768, NonEmptyFlag231768, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    if (p == 0)
        return ret(ctx, 0);
    return ret(ctx, g.ld32(p) != 0 ? 4u : 0u);
}
