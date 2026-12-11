// 0x1F3580 GetWord_33EAC4(): the word at 0x33EAC4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F3580, GetWord_33EAC4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x33EAC4u));
}
