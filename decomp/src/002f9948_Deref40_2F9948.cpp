// 0x2F9948 Deref40_2F9948 (obj): the word at obj->+0x40
#include "decomp_d.h"

PS2X_DECOMP(0x2F9948, Deref40_2F9948, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(g.ld32(arg(ctx, 0) + 0x40)));
}
