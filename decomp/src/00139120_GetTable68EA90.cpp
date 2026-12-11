// 0x139120 GetTable68EA90(i): word i of the table at 0x68EA90. (What the table holds isn't known yet.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x139120, GetTable68EA90, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x68EA90u + arg(ctx, 0) * 4));
}
