// 0x24A5D8 ArrayElementAddr(arr): base (+0) + count field (+0xC) * stride (+4) (32-bit product). 8 call sites.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24A5D8, ArrayElementAddr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0);
    ret(ctx, g.ld32(a) + g.ld32(a + 0xC) * g.ld32(a + 4));
}
