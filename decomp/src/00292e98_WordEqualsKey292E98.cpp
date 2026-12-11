// 0x292E98 WordEqualsKey292E98(p, key): 1 if the word at p (sign-extended) equals key (all 64 bits), else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x292E98, WordEqualsKey292E98, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, sext(g.ld32(arg(ctx, 0))) == reg64(ctx, 5) ? 1u : 0u);
}
