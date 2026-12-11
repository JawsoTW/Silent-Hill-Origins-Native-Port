// 0x2D70A0 ReleaseWhenCountZero2D70A0 (obj): counts obj +0x50 down; when it reaches 0 it calls 0x2B2D68 (obj still in a0) and frees obj +0x4C through
// 0x2B4B40. Returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2D70A0, ReleaseWhenCountZero2D70A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t left = g.ld32(obj + 0x50) - 1;
    g.st32(obj + 0x50, left);
    if (left == 0)
    {
        jal(rdram, ctx, runtime, 0x2B2D68u); // a0 is still obj
        jal(rdram, ctx, runtime, 0x2B4B40u, {g.ld32(obj + 0x4C)});
    }
    ret(ctx, 1);
}
