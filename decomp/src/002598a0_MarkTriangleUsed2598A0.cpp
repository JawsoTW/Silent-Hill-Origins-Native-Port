// 0x2598A0 MarkTriangleUsed2598A0(node, buckets, sides): with fewer than 4 sides it only sets node+0x1C. Otherwise
// the triangle node (see 0x259660) is marked used (+0x18 = 1) and taken out of its bucket list (buckets[byte +0x20],
// linked by +0x10 next / +0x14 prev); then, for each of its three edges, the first unused neighbour on that edge
// (edge+4, then edge+8) moves from its bucket to the head of the next lower one (its +0x20 count drops by one).
#include "ps2x_decomp.h"

namespace
{
// takes node out of the list in buckets[node's +0x20 byte]
void unlink(const ps2x_decomp::Guest &g, uint32_t node, uint32_t buckets)
{
    const uint32_t head = buckets + 4u * g.ld8(node + 0x20u);
    if (g.ld32(head) == node)
    {
        g.st32(head, g.ld32(node + 0x10u));
        const uint32_t first = g.ld32(buckets + 4u * g.ld8(node + 0x20u));
        if (first != 0)
            g.st32(first + 0x14u, 0);
        return;
    }
    const uint32_t next = g.ld32(node + 0x10u);
    if (next != 0)
        g.st32(next + 0x14u, g.ld32(node + 0x14u));
    const uint32_t prev = g.ld32(node + 0x14u);
    if (prev != 0)
        g.st32(prev + 0x10u, g.ld32(node + 0x10u));
}
} // namespace

PS2X_DECOMP(0x2598A0, MarkTriangleUsed2598A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0), buckets = arg(ctx, 1);
    if (static_cast<int32_t>(arg(ctx, 2)) < 4)
    {
        g.st32(node + 0x1Cu, 1);
        return ret(ctx, 1);
    }
    g.st32(node + 0x18u, 1);
    unlink(g, node, buckets);
    for (uint32_t side = 0; side < 3; ++side)
    {
        const uint32_t edge = g.ld32(node + 4u + 4u * side);
        uint32_t other = 0;
        const uint32_t a = g.ld32(edge + 4u);
        if (a != 0 && a != node && g.ld32(a + 0x18u) == 0)
            other = a;
        else
        {
            const uint32_t b = g.ld32(g.ld32(node + 4u + 4u * side) + 8u);
            if (b != 0 && g.ld32(b + 0x18u) == 0)
                other = b;
        }
        if (other == 0)
            continue;
        unlink(g, other, buckets);
        const uint8_t count = static_cast<uint8_t>(g.ld8(other + 0x20u) - 1u);
        g.st8(other + 0x20u, count);
        const uint32_t first = g.ld32(buckets + 4u * count);
        g.st32(other + 0x10u, first);
        if (first != 0)
            g.st32(first + 0x14u, other);
        g.st32(buckets + 4u * g.ld8(other + 0x20u), other);
        g.st32(other + 0x14u, 0);
    }
    return ret(ctx, 3);
}
