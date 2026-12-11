// 0x2E0C00 DestroySoundGroup (grp): frees every node on the ring at grp + 0x10 (+0 next, +4 prev) with 0x2DC200(node, prev, node); then,
// unless the flag bit 0 of +0x18 is set (returns 1), frees grp itself: 0x2E07A8(pool, grp) onto the pool at gp-0x73D0, or
// 0x2DC200(grp) when there is none or grp is that pool
#include "decomp_d.h"

PS2X_DECOMP(0x2E0C00, DestroySoundGroup, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t grp64 = reg64(ctx, 4);
    const uint32_t grp = static_cast<uint32_t>(grp64), head = grp + 0x10;
    for (uint32_t node = g.ld32(head); node != head; node = g.ld32(head))
    {
        const uint32_t prev = g.ld32(node + 4);
        g.st32(prev, g.ld32(node));
        g.st32(g.ld32(node) + 4, g.ld32(node + 4));
        jal(rdram, ctx, runtime, 0x2DC200u, {node, prev, node});
    }
    if ((g.ld32(grp + 0x18) & 1) != 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t pool = g.ld32(0x6BB070u - 0x73D0u);
    setReg(ctx, 6, head); // a2 still holds the (now empty) ring's first link
    if (sext(pool) == grp64 || pool == 0)
    {
        setReg64(ctx, 4, grp64);
        jal(rdram, ctx, runtime, 0x2DC200u);
    }
    else
    {
        setReg64(ctx, 5, grp64);
        jal(rdram, ctx, runtime, 0x2E07A8u, {pool});
    }
    retVoid(ctx);
}
