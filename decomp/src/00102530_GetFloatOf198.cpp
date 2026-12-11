// 0x102530 GetFloatOf198(obj): the float at +4 of what obj's +0x198 points to (in f0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x102530, GetFloatOf198, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    fret(ctx, g.ldf(g.ld32(arg(ctx, 0) + 0x198) + 4));
}
