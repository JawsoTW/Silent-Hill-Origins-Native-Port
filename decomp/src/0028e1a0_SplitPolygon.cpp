// 0x28E1A0 SplitPolygon(polygon, from, to): cuts a polygon (a ring of vertex nodes {next, vertex}: +4 = a node of
// the ring, +8 / +0x10 copied, +0xC = vertex count) along the diagonal from -> to (both nodes of its ring).
// A new polygon (pool *(0x7063B0 + 0x538)) and two new nodes (pool *(0x7063B0 + 0x534), the free-list allocator at
// *(0x730FC8 + 0x118), flags 0x30190) are taken: the nodes from .. before to, plus a copy of to, stay in the old
// polygon; to .. before from, plus a copy of from, go into the new one. Each ring is rebuilt by appending after its
// last node (a lone node points at itself). Returns the new polygon, or 0 when it can't be allocated.
// The game does not check the node allocations: a failed one still gets its vertex written at address 4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x28E1A0, SplitPolygon, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0xB0); // the game keeps the polygon at its +0
    const uint32_t polygon = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2);
    constexpr uint32_t kPools = 0x7063B0u, kAllocator = 0x730FC8u + 0x118u, kFlags = 0x30190u;
    g.st32(stackFrame.at(0), polygon);

    // the allocator is called with what the game has in a0-a3 at that point
    auto allocate = [&](uint32_t pool, uint32_t a2, uint32_t a3) {
        setReg(ctx, 4, g.ld32(pool));
        setReg(ctx, 5, kFlags);
        setReg(ctx, 6, a2);
        setReg(ctx, 7, a3);
        return call(rdram, ctx, runtime, g.ld32(kAllocator));
    };
    // append a node after the ring's last node (0 = empty ring); the node becomes the last
    auto append = [&](uint32_t &last, uint32_t node) {
        if (last == 0)
            g.st32(node, node);
        else
        {
            g.st32(node, g.ld32(last));
            g.st32(last, node);
        }
        last = node;
    };

    const uint32_t newPolygon = allocate(kPools + 0x538u, to, kPools);
    if (newPolygon == 0)
        return ret(ctx, 0);
    g.st32(newPolygon + 0x0u, 0);
    g.st32(newPolygon + 0x4u, 0);
    g.st32(newPolygon + 0x10u, 0);
    g.st32(newPolygon + 0xCu, 0);

    // find `from` in the ring
    uint32_t node = g.ld32(g.ld32(stackFrame.at(0)) + 4u);
    if (node != from)
    {
        do
            node = g.ld32(node);
        while (node != from);
    }

    // from .. before to: kept in the old polygon's new ring
    uint32_t oldLast = 0, oldCount = 0;
    while (node != to)
    {
        const uint32_t next = g.ld32(node);
        append(oldLast, node);
        node = next;
        ++oldCount;
    }
    const uint32_t toCopy = allocate(kPools + 0x534u, kPools, reg(ctx, 7));
    if (toCopy != 0)
    {
        g.st32(toCopy + 0u, 0);
        g.st32(toCopy + 4u, 0xFFFFFFFFu);
    }
    g.st32(toCopy + 4u, g.ld32(to + 4u));
    append(oldLast, toCopy);
    ++oldCount;

    // to .. before from: the new polygon's ring
    uint32_t newLast = 0, newCount = 0;
    while (node != from)
    {
        const uint32_t next = g.ld32(node);
        append(newLast, node);
        node = next;
        ++newCount;
    }
    const uint32_t fromCopy = allocate(kPools + 0x534u, kPools, reg(ctx, 7));
    if (fromCopy != 0)
    {
        g.st32(fromCopy + 0u, 0);
        g.st32(fromCopy + 4u, 0xFFFFFFFFu);
    }
    g.st32(fromCopy + 4u, g.ld32(from + 4u));
    append(newLast, fromCopy);
    ++newCount;

    const uint32_t oldPolygon = g.ld32(stackFrame.at(0));
    const uint32_t keep8 = g.ld32(oldPolygon + 8u), keep10 = g.ld32(oldPolygon + 0x10u);
    g.st32(oldPolygon + 4u, toCopy);
    g.st32(oldPolygon + 0xCu, oldCount);
    g.st32(newPolygon + 4u, fromCopy);
    g.st32(newPolygon + 0xCu, newCount);
    g.st32(newPolygon + 0x10u, keep10);
    g.st32(newPolygon + 8u, keep8);
    return ret(ctx, newPolygon);
}
