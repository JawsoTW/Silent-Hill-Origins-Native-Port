// 0x2AC958 GatherPairsOfBody (world, id, out, max, ids, seen): for body id (world+0x50[id]) when it sits in a world (+0x24) that has it awake
// (+0x64 or +0x5C bit of its own number +0x20): marks id seen, asks 0x2B7EA0 for the ids linked to it (world+0x54 ring,
// sorted when world+8 bit 0) and writes up to max 0x14-byte pairs (+0 body, +8 other body, +4/+0xC 0x8000, +0x10 0).
// Returns the pair count (0 when the body is not awake)
#include "decomp_d.h"

PS2X_DECOMP(0x2AC958, GatherPairsOfBody, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t w = arg(ctx, 0), id = arg(ctx, 1), out = arg(ctx, 2), max = arg(ctx, 3), ids = arg(ctx, 4), seen = arg(ctx, 5);
    const uint32_t body = g.ld32(g.ld32(w + 0x50) + id * 4);
    const uint32_t home = g.ld32(body + 0x24);
    if (home == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t own = g.ld16(body + 0x20), wordOff = (own >> 5) * 4, bit = 1u << (own & 31);
    if ((g.ld32(g.ld32(home + 0x64) + wordOff) & bit) == 0 && (g.ld32(g.ld32(home + 0x5C) + wordOff) & bit) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t seenAt = seen + (id >> 5) * 4;
    g.st32(seenAt, g.ld32(seenAt) | 1u << (id & 31));
    const uint32_t linked = jal(rdram, ctx, runtime, 0x2B7EA0u, {g.ld32(w + 0x54), id & 0xFFFF, ids, seen, g.ld32(w + 8) & 1});
    uint32_t pairs = 0;
    for (uint32_t k = 0; k < linked; ++k)
    {
        const uint32_t other = g.ld16(ids + k * 2);
        if (!(pairs < max))
            continue;
        const uint32_t pair = out + pairs * 0x14, table = g.ld32(w + 0x50);
        g.st16(pair + 4, 0x8000);
        g.st16(pair + 0xC, 0x8000);
        const uint32_t a = g.ld32(table + id * 4);
        ++pairs;
        g.st32(pair + 0x10, 0);
        g.st32(pair, a);
        g.st32(pair + 8, g.ld32(g.ld32(w + 0x50) + other * 4));
    }
    ret(ctx, pairs);
}
