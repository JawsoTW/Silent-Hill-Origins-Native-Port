// 0x312268 __getreent(): newlib's per-thread C library state (errno, rand's seed at +0x58 ...): the one at 0x686CCC.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x312268, getreent, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(0x686CCCu));
}
