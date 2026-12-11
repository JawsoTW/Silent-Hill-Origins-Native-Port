// 0x2EF678 ReleaseOwnerRef (obj): owner = obj->+0x14; --owner->+0x40 (reference count). While references are left nothing
// else happens; at 0 it calls the hook at 0x7310E4(gp-0x6F54 word, owner), then 0x276200(obj). Returns 1 either way
#include "decomp_d.h"

PS2X_DECOMP(0x2EF678, ReleaseOwnerRef, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t owner = g.ld32(obj + 0x14);
    const uint32_t refs = g.ld32(owner + 0x40) - 1;
    g.st32(owner + 0x40, refs);
    if (refs != 0)
    {
        ret(ctx, 1);
        return;
    }
    jal(rdram, ctx, runtime, g.ld32(0x7310E4u), {g.ld32(reg(ctx, 28) - 0x6F54), owner});
    jal(rdram, ctx, runtime, 0x276200u, {obj});
    ret(ctx, 1);
}
