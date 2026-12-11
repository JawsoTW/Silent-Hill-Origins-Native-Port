// 0x1F3028 SetGlobals33E974(a, b): the words at 0x33E974 and 0x33E978 = a, b.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F3028, SetGlobals33E974, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x33E974u, arg(ctx, 0));
    g.st32(0x33E978u, arg(ctx, 1));
    retVoid(ctx);
}
