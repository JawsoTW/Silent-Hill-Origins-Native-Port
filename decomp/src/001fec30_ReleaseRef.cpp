// 0x1FEC30 ReleaseRef(owner, ref): ref {+0 handle, +4 s16 count}; nothing when the handle is the null handle
// (word 0x701A70), the count is 0 or the handle's +0x14 is 0. Otherwise finds the node {+0 next, +4 prev,
// +8 owner, +0xC refs} for owner along the chain from the handle, drops ref's count and the node's refs, and when
// those reach 0: while the handle is busy (+0x34) marks the node free (owner 0) and the handle dirty (+0x30);
// otherwise unlinks it and frees it with 0x1FF620. v0 is what the game leaves there.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FEC30, ReleaseRef, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // pointers may hold any address, special ones included (as the game reads them)
    const uint32_t owner = arg(ctx, 0), ref = arg(ctx, 1);
    const uint32_t handle = g.ld32(ref);
    uint32_t last = g.ld32(0x701A70u);
    if (handle == last)
    {
        ret(ctx, last);
        return;
    }
    if (static_cast<int16_t>(g.ld16(ref + 0x4u)) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint16_t count = g.ld16(ref + 0x4u);
    uint32_t seen = g.ld32(handle + 0x14u); // v0: the last word the walk read
    if (seen == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t node = handle, next = 0;
    for (;; node = next)
    {
        if (node == 0)
        {
            ret(ctx, seen);
            return;
        }
        seen = g.ld32(node + 0x8u);
        next = g.ld32(node);
        if (seen == owner)
            break;
    }
    g.st16(ref + 0x4u, static_cast<uint16_t>(count - 1u));
    const uint32_t refs = g.ld32(node + 0xCu) - 1u;
    g.st32(node + 0xCu, refs);
    if (refs != 0)
    {
        ret(ctx, refs);
        return;
    }
    const uint32_t busy = g.ld32(handle + 0x34u);
    if (busy != 0)
    {
        g.st32(node + 0x8u, 0);
        g.st32(handle + 0x30u, 1);
        ret(ctx, busy);
        return;
    }
    const uint32_t prev = g.ld32(node + 0x4u);
    if (prev != 0)
        g.st32(prev, next);
    if (next != 0)
        g.st32(next + 0x4u, prev);
    // (a1-t1 still hold ref, the handle, the new count, owner and 1, as in the game)
    call(rdram, ctx, runtime, 0x1FF620u, {node, ref, handle, static_cast<uint32_t>(count) - 1u, owner, 1u});
    retVoid(ctx);
}
