// 0x2506A0 GetField8_2506A0(obj): returns obj's word at +8.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2506A0, GetField8_2506A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    return ret(ctx, g.ld32(arg(ctx, 0) + 8u));
}
