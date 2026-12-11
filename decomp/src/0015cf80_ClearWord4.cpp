// 0x15CF80 ClearWord4(unused, p): p->+4 = 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15CF80, ClearWord4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 1) + 4, 0);
    retVoid(ctx);
}
