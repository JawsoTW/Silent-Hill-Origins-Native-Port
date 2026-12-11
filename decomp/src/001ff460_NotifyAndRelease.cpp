// 0x1FF460 NotifyAndRelease(ref): h = *ref; returns 0 when h has no nodes (h+0). Otherwise, with h->busy (+0x34)
// set, calls the virtual function (vtable at obj+4, entry +0x10 {int16 delta, function at +0x14}) of each node's
// object (node+8, skipped when 0 or when its first word is 0) as fn(obj + delta, ref, obj), nodes linked by +0.
// Then clears busy and, when h->dirty (+0x30) is set, frees the unflagged nodes (0x1FF508) and clears it.
// Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FF460, NotifyAndRelease, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t ref = arg(ctx, 0);
    const uint32_t handle = g.ld32(ref);
    uint32_t node = g.ld32(handle);
    if (node == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(handle + 0x34u, 1);
    for (; node != 0; node = g.ld32(node))
    {
        const uint32_t obj = g.ld32(node + 0x8u);
        setReg(ctx, 6, obj); // the game walks with the object in a2 and, once it has one, ref in a1 (both are
        if (obj == 0)        // still there for the 0x1FF508 call below when no virtual call came after)
            continue;
        setReg(ctx, 5, ref);
        if (g.ld32(obj) == 0)
            continue;
        const uint32_t vtable = g.ld32(obj + 0x4u);
        const int16_t delta = static_cast<int16_t>(g.ld16(vtable + 0x10u));
        call(rdram, ctx, runtime, g.ld32(vtable + 0x14u),
             {obj + static_cast<uint32_t>(static_cast<int32_t>(delta)), ref, obj});
    }
    g.st32(g.ld32(ref) + 0x34u, 0);
    const uint32_t h = g.ld32(ref);
    if (g.ld32(h + 0x30u) != 0)
    {
        call(rdram, ctx, runtime, 0x1FF508u, {g.ld32(h)});
        g.st32(g.ld32(ref) + 0x30u, 0);
    }
    ret(ctx, 1);
}
