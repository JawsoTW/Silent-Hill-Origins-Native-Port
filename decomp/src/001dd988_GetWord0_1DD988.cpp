// 0x1DD988 GetWord0_1DD988(obj): returns obj's first word.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DD988, GetWord0_1DD988, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(arg(ctx, 0)));
}
