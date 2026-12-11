// 0x259470 FindOrAddLink259470(freeList, &head, idA, idB, index, targets[]): looks along the list (next +0xC) for
// a link with ids (+2 == idA, +0 == idB, compared as 16-bit) that is not attached yet (+8 == 0). Found: attaches
// it to targets[index] (+8) and bumps the use bytes (+0x20) of both its source (+4) and that target. Otherwise a new
// link comes off the free list (engine free-list alloc, hint 0x30502) with +0 = idA, +2 = idB (the other way round
// from the search: the game's own quirk), +4 = targets[index], +8 = 0, and goes on the front of the list. Gives the
// link.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x259470, FindOrAddLink259470, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x60);
    const uint32_t freeList = arg(ctx, 0), head = arg(ctx, 1);
    const uint32_t idA = arg(ctx, 2) & 0xFFFFu, idB = arg(ctx, 3) & 0xFFFFu;
    const uint32_t index = arg(ctx, 4), targets = arg(ctx, 5);
    uint32_t link = g.ld32(head);
    if (link != 0)
    {
        const uint32_t target = (index << 2) + targets;
        for (; link != 0; link = g.ld32(link + 0xCu))
        {
            if (g.ld16(link + 2u) != idA || g.ld16(link) != idB || g.ld32(link + 8u) != 0)
                continue;
            const uint32_t source = g.ld32(link + 4u);
            g.st8(source + 0x20u, static_cast<uint8_t>(g.ld8(source + 0x20u) + 1u));
            const uint32_t to = g.ld32(target);
            g.st8(to + 0x20u, static_cast<uint8_t>(g.ld8(to + 0x20u) + 1u));
            g.st32(link + 8u, g.ld32(target));
            return ret(ctx, link);
        }
        setReg(ctx, 6, target); // the game leaves this in a2 for the allocator
    }
    const uint32_t made = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {freeList, 0x30502u});
    g.st16(made, static_cast<uint16_t>(idA));
    g.st16(made + 2u, static_cast<uint16_t>(idB));
    g.st32(made + 8u, 0);
    g.st32(made + 4u, g.ld32((index << 2) + targets));
    g.st32(made + 0xCu, g.ld32(head));
    g.st32(head, made);
    return ret(ctx, made);
}
