// 0x3101E8 ReleaseRefCounted (obj): drops one use (+0x90) and frees obj with the free hook at 0x7310D4 when none are left; returns 1 (0 for
// no obj)
#include "decomp_d.h"

PS2X_DECOMP(0x3101E8, ReleaseRefCounted, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t uses = g.ld32(obj + 0x90) - 1;
    g.st32(obj + 0x90, uses);
    if (uses == 0)
        jal(rdram, ctx, runtime, g.ld32(0x7310D4u));
    ret(ctx, 1);
}
