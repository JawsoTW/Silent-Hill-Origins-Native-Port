// 0x289410 IsWord1(obj): 1 when *p is 1, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x289410, IsWord1, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(obj) == 1 ? 1u : 0u);
}
