// 0x2E37C0 DestroyNode2E37C0 (node): the counterpart of CreateNode2E3C58. Destroys the children on its ring +0x10 first (each link is child +0x18;
// a 0 answer returns 0), calls its +0x38 hook with it, empties the extension rings (+0x4C's ring at +4 through 0x2DB0E0(entry
// - 0x14) when bit 2 is set, +0x50's through 0x2E89F8(entry - 0x20) for bit 3), lets go of +0x48 (0x2E0B40 for bit 6, else
// 0x2E1268 for bit 7) and clears it, unlinks itself from its owner (+0x18 / +0x1C; not the root node 0x708388), then
// 0x2E43F8 and 0x2DF5D8. Extensions it allocated (bit 3 without 5, bit 2 without 4) and the node itself (bit 1) go back to
// their pools 0x708360 / 0x708338 / 0x708310 through 0x2E07A8. Returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2E37C0, DestroyNode2E37C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0), children = node + 0x10;
    while (g.ld32(children) != children)
        if (jal(rdram, ctx, runtime, 0x2E37C0u, {g.ld32(children) - 0x18}) == 0)
        {
            ret(ctx, 0);
            return;
        }
    const uint32_t hook = g.ld32(node + 0x38);
    if (hook != 0)
        jal(rdram, ctx, runtime, hook, {node});
    if (g.ld32(node + 0xC) & 4)
    {
        const uint32_t ring = g.ld32(node + 0x4C) + 4;
        while (g.ld32(ring) != ring)
            jal(rdram, ctx, runtime, 0x2DB0E0u, {g.ld32(ring) - 0x14});
    }
    if (g.ld32(node + 0xC) & 8)
    {
        const uint32_t ring = g.ld32(node + 0x50);
        while (g.ld32(ring) != ring)
            jal(rdram, ctx, runtime, 0x2E89F8u, {g.ld32(ring) - 0x20});
    }
    const uint32_t held = g.ld32(node + 0x48);
    if (held != 0)
    {
        const uint32_t flags = g.ld32(node + 0xC);
        if (flags & 0x40)
            jal(rdram, ctx, runtime, 0x2E0B40u, {held});
        else if (flags & 0x80)
            jal(rdram, ctx, runtime, 0x2E1268u, {held});
        g.st32(node + 0x48, 0);
    }
    if (node != 0x708388u)
    {
        g.st32(g.ld32(node + 0x1C), g.ld32(node + 0x18));
        g.st32(g.ld32(node + 0x18) + 4, g.ld32(node + 0x1C));
    }
    jal(rdram, ctx, runtime, 0x2E43F8u, {node});
    jal(rdram, ctx, runtime, 0x2DF5D8u, {node});
    uint32_t flags = g.ld32(node + 0xC);
    if ((flags & 8) && !(flags & 0x20))
    {
        jal(rdram, ctx, runtime, 0x2E07A8u, {0x708360u, g.ld32(node + 0x50)});
        flags = g.ld32(node + 0xC);
    }
    if ((flags & 4) && !(flags & 0x10))
        jal(rdram, ctx, runtime, 0x2E07A8u, {0x708338u, g.ld32(node + 0x4C)});
    setReg(ctx, 5, node); // a1 = node in a delay slot, called or not (it is what a1 holds on return)
    if (g.ld32(node + 0xC) & 2)
        jal(rdram, ctx, runtime, 0x2E07A8u, {0x708310u, node});
    ret(ctx, 1);
}
