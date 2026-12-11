// 0x206020 Global5C0294_206020(): the word at 0x5C0294.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x206020, Global5C0294_206020, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x5C0294u));
}
