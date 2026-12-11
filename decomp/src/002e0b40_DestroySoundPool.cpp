// 0x2E0B40 DestroySoundPool (p): unlinks p from its list (+0x1C next, +0x20 prev) and frees every node on the ring at p + 0x10 with
// 0x2DC200(node, prev, node); then, unless the flag bit 0 of +0x18 is set (returns 1), frees p itself: 0x2E07A8(pool, p) onto
// the pool at gp-0x73D0, or 0x2DC200(p) when there is none or p is that pool
#include "decomp_d.h"

PS2X_DECOMP(0x2E0B40, DestroySoundPool, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t p64 = reg64(ctx, 4);
    const uint32_t p = static_cast<uint32_t>(p64), head = p + 0x10;
    const uint32_t prev = g.ld32(p + 0x20);
    g.st32(prev, g.ld32(p + 0x1C));
    g.st32(g.ld32(p + 0x1C) + 4, g.ld32(p + 0x20));
    for (uint32_t node = g.ld32(head); node != head; node = g.ld32(head))
    {
        const uint32_t before = g.ld32(node + 4);
        g.st32(before, g.ld32(node));
        g.st32(g.ld32(node) + 4, g.ld32(node + 4));
        jal(rdram, ctx, runtime, 0x2DC200u, {node, before, node});
    }
    if ((g.ld32(p + 0x18) & 1) != 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t pool = g.ld32(0x6BB070u - 0x73D0u);
    setReg(ctx, 6, head); // a2 still holds the (now empty) ring's first link
    if (sext(pool) == p64 || pool == 0)
    {
        setReg64(ctx, 4, p64);
        jal(rdram, ctx, runtime, 0x2DC200u);
    }
    else
    {
        setReg64(ctx, 5, p64);
        jal(rdram, ctx, runtime, 0x2E07A8u, {pool});
    }
    retVoid(ctx);
}
