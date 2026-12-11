// 0x1E48B8 SetGlobal33E72C(value): the word at 0x33E72C = value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E48B8, SetGlobal33E72C, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x33E72Cu, arg(ctx, 0));
    retVoid(ctx);
}
